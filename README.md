Files included in this repository are r43.c and r11.c that implements both output for testing and benchmarking\
\
\
To compile, using gcc, the 64-bit oriented r43:\
\
gcc -o r43 r43.c -O3 -D_USE_MAIN_ \
gcc -o r43_b r43.c -O3 -D_BENCHMARK_ \
\
\
To compile, using gcc, the 32-bit oritented r11:\
\
gcc -o r11 r11.c -O3 -D_USE_MAIN_ \
gcc -o r11_b r11.c -O3 -D_BENCHMARK_ \
\
\
Explanation of the algorithm is in the file:\
\
r43.pdf\
\
\
Author contact\
daniel.nager@gmail.com
