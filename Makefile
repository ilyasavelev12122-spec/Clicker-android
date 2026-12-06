# Makefile для GBA (TONC)
TARGET := gba-clicker
BUILD := build
SOURCES := .

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment.")
endif

include $(DEVKITARM)/gba_rules

CFLAGS := -g -Wall -O2 -mthumb -mthumb-interwork -ffunction-sections -fdata-sections
LDFLAGS := -specs=gba.specs -Wl,--gc-sections

LIBS := -ltonc
LIBDIRS := $(LIBTONC)

export OUTPUT := $(CURDIR)/$(TARGET)
export VPATH := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR := $(CURDIR)/$(BUILD)

CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
export OFILES_SRC := $(CFILES:.cpp=.o)
export OFILES := $(OFILES_SRC)
export INCLUDE := $(foreach dir,$(SOURCES),-I$(CURDIR)/$(dir)) \
                  $(foreach dir,$(LIBDIRS),-I$(dir)/include)

.PHONY: $(BUILD) clean all

all: $(BUILD)

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

clean:
	@echo clean ...
	@rm -fr $(BUILD) $(TARGET).elf $(TARGET).gba

else

DEPENDS := $(OFILES:.o=.d)

$(OUTPUT).gba : $(OUTPUT).elf
	@$(OBJCOPY) -O binary $< $@
	@gbafix $@

$(OUTPUT).elf : $(OFILES)

%.o : %.cpp
	@echo $(notdir $<)
	@$(CC) -MMD -MP -MF $(DEPSDIR)/$*.d $(CFLAGS) $(INCLUDE) -c $< -o $@

-include $(DEPENDS)

endif
