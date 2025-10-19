@echo off
del *.bak *.o *.dll

@ECHO make sure QUESTA_HOME is pointing to the Questa root directory (1 level above win64)

%QUESTA_HOME%\gcc-7.4.0-mingw64vc16\bin\gcc -g -c -Wall -I. -I%QUESTA_HOME%/include gdbcoms.c
%QUESTA_HOME%\gcc-7.4.0-mingw64vc16\bin\gcc -g -c -Wall -I. -I%QUESTA_HOME%/include riscvdecode.c
%QUESTA_HOME%\gcc-7.4.0-mingw64vc16\bin\gcc -g -c -Wall -I. -I%QUESTA_HOME%/include socket.c

%QUESTA_HOME%\gcc-7.4.0-mingw64vc16\bin\gcc -g -c -Wall -I. -I%QUESTA_HOME%/include memport_fli.c
%QUESTA_HOME%\gcc-7.4.0-mingw64vc16\bin\gcc -shared -lm -o  memport_fli.dll gdbcoms.o socket.o riscvdecode.o memport_fli.o -L%QUESTA_HOME%/win64 -lmtipli -lws2_32

del *.o
copy /Y memport_fli.dll ..\sim
