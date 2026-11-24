# make            build bin/compiler (a launcher for src/main.py)
# make test       comment check + phase 1-3 tests + unit tests
# make run-all    build, then every test program through SPIM (OPT=-O2 / ALL_LEVELS=1 as in run.sh)
# make logs      write every phase's output for every test program under logs/
# make log FILE=prog.c   the same for one program
# make asm FILE=prog.c [OPT=-O2]   compile one program to out/prog.s
VENV_PYTHON = ./venv/bin/python
PYTHON ?= $(shell if [ -x "$(VENV_PYTHON)" ]; then echo "$(VENV_PYTHON)"; else echo "python3"; fi)
COMPILER = bin/compiler

all: $(COMPILER)

$(COMPILER): src/main.py
	mkdir -p bin
	printf '#!/bin/sh\nPY=$$(dirname "$$0")/../venv/bin/python\n[ -x "$$PY" ] || PY=python3\nexec "$$PY" "$$(dirname "$$0")/../src/main.py" "$$@"\n' > $@
	chmod +x $@

setup:
	python3 -m venv venv
	./venv/bin/pip install -r requirements.txt

asm: all
	mkdir -p out
	$(COMPILER) $(FILE) -o out/$(basename $(notdir $(FILE))).s $(OPT)

test:
	$(PYTHON) test/run_tests.py

logs: all
	sh tools/make_logs.sh

log: all
	sh tools/make_logs.sh $(FILE)

run-all: all
	./run.sh $(COMPILER)

clean:
	find . -type d -name "__pycache__" -exec rm -rf {} +
	find . \( -name "parsetab.py" -o -name "parser.out" \) -delete
	rm -rf bin/ out/ logs/

.PHONY: all asm setup test logs log run-all clean
