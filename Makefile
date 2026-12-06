# Makefile для GBA (Обход бага со specs)
TARGET := gba-clicker
BUILD := build
SOURCES := .

CFLAGS := -g -Wall -O2 -mthumb -mthumb-interwork -ffunction-sections -fdata-sections
# Убрали -specs, оставили только базовые флаги
LDFLAGS := -Wl,--gc-sections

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

all: $(BUILD) $(OUTPUT).gba

$(BUILD):
	@mkdir -p $@

$(OUTPUT).gba : $(OUTPUT).elf
	@$(OBJCOPY) -O binary $< $@
	@gbafix $@

$(OUTPUT).elf : $(OFILES)
	@$(CC) $(LDFLAGS) -o $@ $(OFILES) $(LIBS)

%.o : %.cpp
	@echo $(notdir $<)
	@$(CC) -MMD -MP -MF $(DEPSDIR)/$*.d $(CFLAGS) $(INCLUDE) -c $< -o $@

-include $(DEPSDIR)/*.d

clean:
	@rm -fr $(BUILD) $(OFILES) $(OUTPUT).elf $(OUTPUT).gba
