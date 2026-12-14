iscas: iscas.cpp
	g++ -std=c++17 iscas.cpp -o iscas

test: iscas
	sh tests/run_tests.sh

.PHONY: test
