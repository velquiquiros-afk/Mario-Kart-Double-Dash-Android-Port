Run NDK_PATH=$(ls -d $ANDROID_HOME/ndk/* | sort -V | tail -n 1)
Usando NDK: /usr/local/lib/android/sdk/ndk/30.0.16248370
-- The C compiler identification is Clang 21.0.0
-- The CXX compiler identification is Clang 21.0.0
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /usr/local/lib/android/sdk/ndk/30.0.16248370/toolchains/llvm/prebuilt/linux-x86_64/bin/clang - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/local/lib/android/sdk/ndk/30.0.16248370/toolchains/llvm/prebuilt/linux-x86_64/bin/clang++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (11.6s)
-- Generating done (0.1s)
-- Build files have been written to: /home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/build
[ 25%] Building CXX object CMakeFiles/main.dir/android_main.cpp.o
[ 50%] Building C object CMakeFiles/main.dir/cpu.c.o
[ 75%] Building C object CMakeFiles/main.dir/generated.c.o
In file included from /home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/cpu.c:4:
/home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/cpu.h:4:10: fatal error: 'common/types.h' file not found
    4 | #include "common/types.h"
      |          ^~~~~~~~~~~~~~~~
In file included from /home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/generated.c:2:
/home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/generated.h:15:10: fatal error: 'cpu/cpu.h' file not found
   15 | #include DOLRECOMP_CPU_HEADER
      |          ^~~~~~~~~~~~~~~~~~~~
/home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/generated.h:13:30: note: expanded from macro 'DOLRECOMP_CPU_HEADER'
   13 | #define DOLRECOMP_CPU_HEADER "cpu/cpu.h"
      |                              ^~~~~~~~~~~
1 error generated.
gmake[2]: *** [CMakeFiles/main.dir/build.make:107: CMakeFiles/main.dir/generated.c.o] Error 1
gmake[2]: *** Waiting for unfinished jobs....
1 error generated.
gmake[2]: *** [CMakeFiles/main.dir/build.make:93: CMakeFiles/main.dir/cpu.c.o] Error 1
In file included from /home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/android_main.cpp:7:
/home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/generated.h:15:10: fatal error: 'cpu/cpu.h' file not found
   15 | #include DOLRECOMP_CPU_HEADER
      |          ^~~~~~~~~~~~~~~~~~~~
/home/runner/work/Mario-Kart-Double-Dash-Android-Port/Mario-Kart-Double-Dash-Android-Port/generated.h:13:30: note: expanded from macro 'DOLRECOMP_CPU_HEADER'
   13 | #define DOLRECOMP_CPU_HEADER "cpu/cpu.h"
      |                              ^~~~~~~~~~~
1 error generated.
gmake[2]: *** [CMakeFiles/main.dir/build.make:79: CMakeFiles/main.dir/android_main.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:87: CMakeFiles/main.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
Error: Process completed with exit code 2.
