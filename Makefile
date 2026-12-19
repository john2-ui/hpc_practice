PYTHON ?= python3
ID ?= 01.01
.PHONY: help doctor list show grade reference verify sanitize score
help:
	@echo "make doctor | list | show ID=01.01 | grade ID=01.01 | reference ID=P01 | verify | sanitize"
doctor list verify sanitize:
	@$(PYTHON) tools/lab.py $@
show grade reference:
	@$(PYTHON) tools/lab.py $@ "$(ID)"
score:
	@$(PYTHON) tools/lab.py score "$(ID)" $(POINTS)

.PHONY: progress
progress:
	@$(PYTHON) tools/progress.py
