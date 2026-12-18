.PHONY: all test clean

all:
	cmake -S . -B build
	cmake --build build

test:
	cmake -S . -B build -DBUILD_TEST=ON
	cmake --build build
	cd build && ctest --output-on-failure

clean:
	cmake --build build --target clean

%:
	cmake -S . -B build
	cmake --build build --target $@
