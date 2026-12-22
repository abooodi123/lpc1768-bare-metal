EXAMPLES := $(sort $(wildcard 0*))

all clean: $(EXAMPLES)

$(EXAMPLES):
	$(MAKE) -C $@ $(MAKECMDGOALS)

.PHONY: all clean $(EXAMPLES)
