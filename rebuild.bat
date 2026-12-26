set folder=./out/build
cd %folder%

for /F "delims=" %%i in ('dir /b') do (rmdir "%%i" /s/q || del "%%i" /s/q)

cd ../../src

cmake -S .. -B ../out/build -DCMAKE_BUILD_TYPE=Debug

cmake --build ../out/build -v

rem cmake --build ../out/build --target package -v