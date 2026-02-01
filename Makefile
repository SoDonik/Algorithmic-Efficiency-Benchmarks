.PHONY: all clean generate benchmark visualize

CXX = g++
CXXFLAGS = -std=c++17 -O3 -march=native

BINDIR = bin

all: $(BINDIR) compile

$(BINDIR):
	mkdir -p $(BINDIR)

compile: $(BINDIR) $(BINDIR)/edmonds_opt $(BINDIR)/dc_poly_opt $(BINDIR)/tree_opt \
         $(BINDIR)/brute_naive $(BINDIR)/sim_naive $(BINDIR)/dfs_naive

# Optimized implementations
$(BINDIR)/edmonds_opt: optimized/edmonds_blossom.cpp | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(BINDIR)/dc_poly_opt: optimized/dc_polynomial_dp.cpp | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(BINDIR)/tree_opt: optimized/tree_binary_lifting.cpp | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

# Naive implementations
$(BINDIR)/brute_naive: naive/brute_matching.cpp | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(BINDIR)/sim_naive: naive/simulation_dp.cpp | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(BINDIR)/dfs_naive: naive/dfs_tree_query.cpp | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

generate:
	python3 benchmarks/generate_data.py

benchmark: compile generate
	python3 benchmarks/benchmark.py

visualize:
	python3 benchmarks/visualize.py

report: benchmark visualize
	@echo "Benchmark complete! Check results/ folder."

clean:
	rm -rf $(BINDIR) data/*.txt results/*
