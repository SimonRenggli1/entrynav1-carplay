# entrynav1-carplay: entry-carplay's CarPlay core with a mock hardware layer, for work without a head unit.
# SPDX-License-Identifier: GPL-3.0-only
#
#   make deps    upstream's third-party sources (lwIP, Monocypher, Mbed TLS; fixed versions, checksummed)
#   make test    host tests (macOS or Linux, no hardware)
#   make arm     build/arm/en1_carplay_mock: the core + the mock layer, 32-bit ARM Linux
#   make check   ELF and glibc symbol versions of the ARM binary
#
# The ARM target is a guess until an EntryNav1's own binaries are read (HARDWARE.md, open questions):
# hard float, glibc 2.15 symbols at most, and no NEON (a Tegra 2 has none).

U        := upstream/entry-carplay
ZIG      ?= python3 -m ziglang
TARGET   ?= arm-linux-gnueabihf.2.15
MCPU     ?= cortex_a9-neon
ARM_CC   := $(ZIG) cc -target $(TARGET) -mcpu=$(MCPU)
HOST_CC  ?= cc

LW       := $(U)/deps/lwip/src
MONO     := $(U)/deps/monocypher/src
TLS      := $(U)/deps/mbedtls-3.6.7
INC      := -Isrc -I$(U)/src -I$(U)/src/lwip_port -I$(LW)/include -I$(MONO) -I$(MONO)/optional -I$(TLS)/include

LWIP_SRC := $(addprefix $(LW)/core/,init.c def.c inet_chksum.c ip.c mem.c memp.c netif.c pbuf.c sys.c tcp.c \
            tcp_in.c tcp_out.c timeouts.c udp.c) \
            $(addprefix $(LW)/core/ipv6/,ethip6.c icmp6.c inet6.c ip6.c ip6_addr.c ip6_frag.c mld6.c nd6.c) \
            $(addprefix $(LW)/api/,api_lib.c api_msg.c err.c netbuf.c sockets.c tcpip.c) $(LW)/netif/ethernet.c
CRYPTO   := $(MONO)/monocypher.c $(MONO)/optional/monocypher-ed25519.c
# upstream's CP_SRC without its five EntryNav2 files (cp_display_evo, cp_touch_evo, cp_knob_evo, cp_alsa_evo,
# cp_source_evo): the mock layer provides what they did
CORE     := $(addprefix $(U)/src/,entry_carplay.c cp_util.c cp_acp.c cp_usb_linux.c cp_lockdown.c cp_iap2.c cp_ncm.c \
            cp_net_lwip.c cp_bplist.c cp_crypto.c cp_airplay.c cp_screen.c cp_audio.c cp_mic.c cp_input.c cp_ui.c \
            cp_resample.c cp_panel.c lwip_port/sys_arch.c)
TLS_LIBS := $(addprefix $(U)/build/arm/,libmbedtls.a libmbedx509.a libmbedcrypto.a)
HOST_TLS := $(U)/build/host/tls/library
CFLAGS   := -Wall -Wextra -std=gnu99 -D_GNU_SOURCE

.PHONY: deps test arm check clean
deps:
	git submodule update --init
	cd $(U) && python3 -I tools/prepare_deps.py

arm: build/arm/en1_carplay_mock
build/arm/en1_carplay_mock: src/en1_hal_mock.c src/en1_hal_mock.h $(CORE)
	mkdir -p build/arm
	$(MAKE) -C $(U) ARM_CC="$(ARM_CC)" ARM_AR="$(ZIG) ar" build/arm/tls.stamp
	$(ARM_CC) -O2 $(CFLAGS) $(INC) -c src/en1_hal_mock.c -o build/arm/en1_hal_mock.o
	$(ARM_CC) -O2 -w -std=gnu99 -D_GNU_SOURCE -pthread $(INC) $(CORE) $(LWIP_SRC) $(CRYPTO) build/arm/en1_hal_mock.o \
	    $(TLS_LIBS) -ldl -lm -o $@

check: build/arm/en1_carplay_mock
	python3 -I $(U)/tools/check_elf.py $<

# the mock layer, then upstream's own host tests of the parts that are not EntryNav2's (its `make test` also
# runs the USB descriptor and Apple chip tests, which need Linux headers and GNU ld: run in CI)
test:
	mkdir -p build/host
	$(HOST_CC) -O1 -g $(CFLAGS) $(INC) tests/test_hal_mock.c src/en1_hal_mock.c -lm -o build/host/test_hal_mock
	./build/host/test_hal_mock
	mkdir -p $(U)/build/host && (test -d $(U)/build/host/tls || cp -r $(TLS) $(U)/build/host/tls)
	$(MAKE) -C $(HOST_TLS) CC="$(HOST_CC)" CFLAGS="-O2" libmbedcrypto.a >build/host/tls.log 2>&1
	$(HOST_CC) -O1 -g -w -std=gnu99 -D_GNU_SOURCE $(INC) $(U)/src/test_ncm_host.c $(U)/src/cp_ncm.c \
	    $(U)/src/cp_net_lwip.c $(U)/src/cp_util.c $(U)/src/lwip_port/sys_arch.c $(LWIP_SRC) \
	    $(HOST_TLS)/libmbedcrypto.a -pthread -o build/host/test_ncm_host
	./build/host/test_ncm_host
	$(HOST_CC) -O1 -g $(CFLAGS) $(INC) $(U)/src/test_panel_host.c $(U)/src/cp_panel.c -lm -o build/host/test_panel_host
	./build/host/test_panel_host

clean:
	rm -rf build $(U)/build
