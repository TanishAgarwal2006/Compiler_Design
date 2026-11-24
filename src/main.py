import os
import sys

from phase1_lexical_analysis.lexer import build_lexer
from phase2_syntax_analysis.ast_nodes import format_ast
from phase2_syntax_analysis.parser import parse_source
from common.errors import clear_errors, lex_errors, syntax_errors, semantic_errors
from common.symbol_classifier import format_enriched_token_table, format_symbol_table
from phase3_intermediate_code.semantic_analyzer import analyze, format_semantic
from phase3_intermediate_code.ir_generator import generate, GenError
from phase3_intermediate_code.tac import format_module
from phase4_optimization_codegen.optimizer import optimize, format_stats
from phase4_optimization_codegen.mips_generator import generate_mips

def read_source(filename: str) -> str:
    try:
        with open(filename, "r", encoding="utf-8") as source_file:
            return source_file.read()
    except FileNotFoundError:
        print(f"Error: The file '{filename}' was not found.")
        sys.exit(1)
    except OSError as exc:
        print(f"Error reading file '{filename}': {exc}")
        sys.exit(1)


def tokenize_source(code: str):
    """Return the token table for one source file."""
    lexer = build_lexer()
    lexer.lineno = 1
    lexer.input(code)

    token_rows = []
    in_typedef = False
    brace_depth = 0
    while True:
        tok = lexer.token()
        if not tok:
            break
        token_rows.append((tok.value, tok.type))
        if tok.type == "TYPEDEF":
            in_typedef = True
        elif tok.type == "LBRACE":
            brace_depth += 1
        elif tok.type == "RBRACE":
            brace_depth -= 1
        elif in_typedef and brace_depth == 0 and tok.type == "IDENTIFIER":
            # Only the name at the end of the typedef (brace depth back to 0)
            # is the type being introduced - a member inside "typedef struct
            # { ... } P;" must stay an ordinary IDENTIFIER, not a TYPENAME.
            lexer.typedefs.add(tok.value)
        if tok.type == "SEMI" and brace_depth == 0:
            in_typedef = False

    return token_rows


def print_errors() -> None:
    if lex_errors:
        print("--- Lexical Errors Detected ---")
        for err in lex_errors:
            print(err)
    if syntax_errors:
        print("--- Syntax Errors Detected ---")
        for err in syntax_errors:
            print(err)
    if semantic_errors:
        print("--- Semantic Errors Detected ---")
        for err in semantic_errors:
            print(err)


def main() -> None:
    """Driver: parse the command line, run the phases that were asked for and
    print or write their results (IR, optimised IR, optimiser statistics)."""
    if len(sys.argv) < 2:
        print("Usage: python src/main.py <source_file> [--tokens] [--ast] [--symbols] [--semantic] [--tac] [-o <file.ir|file.s>] [-S <file.s>] [-O0|-O1|-O2] [--opt-tac] [--stats] [--all] [--ast-file <file>]")
        sys.exit(1)

    filename = sys.argv[1]
    raw_args = sys.argv[2:]
    flags = set()
    ast_file_path = None
    ir_path = None
    asm_path = None
    opt_level = 1

    idx = 0
    while idx < len(raw_args):
        arg = raw_args[idx]
        if arg == "--ast-file" and idx + 1 < len(raw_args):
            ast_file_path = raw_args[idx + 1]
            flags.add("--ast")
            idx += 2
        elif arg in ("-o", "-S") and idx + 1 < len(raw_args):
            if arg == "-S" or raw_args[idx + 1].endswith(".s"):
                asm_path = raw_args[idx + 1]          # the extension decides (P3)
            else:
                ir_path = raw_args[idx + 1]
                flags.add("--tac")
            idx += 2
        elif arg in ("-O0", "-O1", "-O2"):
            opt_level = int(arg[2])
            idx += 1
        else:
            flags.add(arg)
            idx += 1

    if "--opt-tac" in flags:
        flags.add("--tac")

    if "--all" in flags:
        flags.update({"--tokens", "--ast", "--symbols", "--semantic"})

    if not (flags or asm_path):
        flags.add("--semantic")                  # no option: check the program through phase 3
    show_tokens = "--tokens" in flags
    show_ast = "--ast" in flags
    show_symbols = "--symbols" in flags
    run_tac = "--tac" in flags
    show_stats = "--stats" in flags
    run_semantic = "--semantic" in flags or run_tac or show_stats or asm_path
    # with --tac alone, stdout carries only the IR
    quiet = bool(flags or asm_path) and not (flags & {"--all", "--semantic"})

    code = read_source(filename)
    clear_errors()

    token_rows = tokenize_source(code)
    if lex_errors:
        print_errors()
        sys.exit(1)

    ast = parse_source(code)
    if lex_errors or syntax_errors or ast is None:
        print_errors()
        sys.exit(1)

    enriched_tokens_str = format_enriched_token_table(token_rows, ast)
    symbol_table_str = format_symbol_table(ast)
    ast_nodes_str = format_ast(ast)

    if show_tokens:
        print("Enriched Token Table (Phase 1 Lexical Analysis + Phase 2 Classification):")
        print("=" * 55)
        print(enriched_tokens_str)
        print()

    if not quiet:
        print("Syntax analysis successful.")

    if run_semantic:
        result = analyze(ast)
        if semantic_errors:
            print()
            print_errors()
            sys.exit(1)
        if not quiet:
            print("Semantic analysis successful.")
            print()
            print(format_semantic(result))

    if run_tac or show_stats or asm_path:
        try:
            module = generate(ast, result)
            ir_text = format_module(module)       # unoptimised text, kept for -o
        except GenError as exc:
            semantic_errors.append(f"semantic error at line {exc.line}: {exc.message}")
            print_errors()
            sys.exit(1)
        if "--opt-tac" in flags or show_stats or asm_path:
            stats = {}
            optimize(module, opt_level, stats)
            if "--opt-tac" in flags:
                ir_text = format_module(module)
        if run_tac and ir_path:
            ir_dir = os.path.dirname(ir_path)
            if ir_dir:
                os.makedirs(ir_dir, exist_ok=True)
            with open(ir_path, "w", encoding="utf-8") as ir_file:
                ir_file.write(ir_text)
            print(f"IR written to {ir_path}")
        elif run_tac:
            print(ir_text, end="")
        if asm_path:
            asm_dir = os.path.dirname(asm_path)
            if asm_dir:
                os.makedirs(asm_dir, exist_ok=True)
            with open(asm_path, "w", encoding="utf-8") as asm_file:
                asm_file.write(generate_mips(module, opt_level, filename))
            print(f"Assembly written to {asm_path}")
        if show_stats:
            print(format_stats(stats, opt_level))

    if show_symbols:
        print()
        print("Detailed Symbol Table:")
        print(symbol_table_str)

    if show_ast:
        print()
        print("Abstract Syntax Tree:")
        print(ast_nodes_str)

    if ast_file_path:
        with open(ast_file_path, "a", encoding="utf-8") as ast_f:
            ast_f.write("----------------------------------------\n")
            ast_f.write(f"AST for: {filename}\n")
            ast_f.write("----------------------------------------\n")
            ast_f.write(ast_nodes_str + "\n\n")


def run_deep() -> None:
    """Run main() on a big thread stack so deeply nested input is compiled, not crashed;
    if even that overflows, report a clean error (exit 1) instead of a traceback."""
    import threading
    code = [0]

    def target():
        try:
            main()
        except RecursionError:
            print("error: input is too deeply nested or too long to compile", file=sys.stderr)
            code[0] = 1
        except SystemExit as exc:
            code[0] = exc.code if isinstance(exc.code, int) else (0 if exc.code is None else 1)

    sys.setrecursionlimit(200000)
    for _sz in (512 * 1024 * 1024, 64 * 1024 * 1024, 32 * 1024 * 1024, 0):
        try:
            threading.stack_size(_sz)
            break
        except (ValueError, OverflowError):
            pass
    t = threading.Thread(target=target)
    t.start()
    t.join()
    sys.exit(code[0])


if __name__ == "__main__":
    run_deep()
