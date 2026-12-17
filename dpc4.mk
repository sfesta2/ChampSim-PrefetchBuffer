# Each submission may provide its own Pythia. Configure one at a time.
studied := BertiGO EDP SPPAM gBerti
models := $(studied) Emender VIP sBerti uMAMA baseline nopref

.PHONY: paper all $(models)
.NOTPARALLEL:
paper: $(studied)
all: $(models)

$(models):
	python3 config.sh --join chain --no-compile-all-modules --prefetcher-dir submissions/$@ dpc4/1C.*.$@.json
	$(MAKE) -f Makefile DPC4_ONLY=1 DPC4_EXTRA=$(if $(filter Emender,$@),prefetcher/pythia)

# Usage: make -f dpc4.mk run MODEL=EDP BW=fullBW TRACE=trace.xz
BW ?= fullBW
WARMUP ?= 1000000
ROI ?= 20000000
STATS ?= stats.json
pb_BertiGO := 64
pb_EDP := 64
pb_SPPAM := 64
pb_gBerti := 32
vc_BertiGO := 32
vc_EDP := 16
vc_SPPAM := 8
vc_gBerti := 32

.PHONY: run control help
run control:
	@test -f "$(TRACE)" && test -x "bin/1C.$(BW).$(MODEL)" || { echo "Check TRACE and build MODEL first"; exit 1; }
	@test ! -e "$(STATS)" || { echo "Choose a new STATS path"; exit 1; }
	@test "$@" = control || test -n "$(pb_$(MODEL))" || { echo "Use control for this model"; exit 1; }
	env -i PATH="$$PATH" LD_LIBRARY_PATH="$${LD_LIBRARY_PATH:-}" \
	  CHAMPSIM_EVICTION_TRACKING=1 CHAMPSIM_EVICTION_MAX_LINES=262144 \
	  CHAMPSIM_PF_BUFFER_L1D=$(if $(filter run,$@),$(pb_$(MODEL)),0) \
	  CHAMPSIM_PF_BUFFER_L2C=$(if $(filter run,$@),2048,0) CHAMPSIM_PF_BUFFER_LLC=$(if $(filter run,$@),4096,0) \
	  CHAMPSIM_PF_BUFFER_WINDOW_L1D=124 CHAMPSIM_PF_BUFFER_WINDOW_L2C=124 CHAMPSIM_PF_BUFFER_WINDOW_LLC=124 \
	  CHAMPSIM_PF_BUFFER_SIGMA_L1D=1.0 CHAMPSIM_PF_BUFFER_SIGMA_L2C=-2.0 CHAMPSIM_PF_BUFFER_SIGMA_LLC=2.0 \
	  CHAMPSIM_VICTIM_POLICY=prefetch_displacements CHAMPSIM_VICTIM_CACHE_L1D=$(if $(filter run,$@),$(vc_$(MODEL)),0) \
	  CHAMPSIM_VICTIM_SKIP_UNTOUCHED_LOCAL_PREFETCH=0 CHAMPSIM_VICTIM_SWAP_ON_HIT=0 CHAMPSIM_VICTIM_SEPARATE_FILL=0 \
	  bin/1C.$(BW).$(MODEL) --warmup-instructions $(WARMUP) --simulation-instructions $(ROI) --hide-heartbeat --json="$(STATS)" "$(TRACE)"

help:
	@echo "Install dependencies with vcpkg install, or pass TRIPLET_DIR=/path/to/x64-linux."
	@echo "make -f dpc4.mk -j4 paper    # $(studied), both bandwidths"
	@echo "make -f dpc4.mk -j4 all      # includes the six comparison models"
	@echo "make -f dpc4.mk run MODEL=EDP BW=fullBW TRACE=trace.xz STATS=edp.json"
	@echo "Use control for PB=VC=0. Default WARMUP=1000000 ROI=20000000."
