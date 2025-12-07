@ECHO OFF


::
:: Initial check.
:: Verify if the SDK is correctly configurated
::
IF "%OSDK%"=="" GOTO ErCfg


::
:: Set the build paremeters
::
CALL osdk_config.bat

%OSDK%\bin\bin2txt -s1 -f2 -n16 xmassong.pt3 xmassongpt3.s _xmassongpt3
%OSDK%\bin\pictconv -m0 -f0 -o4_xmaspic -a0 -d3 -n20 xmasoric2.png xmaspic.s 

::
:: Launch the compilation of files
::
CALL %OSDK%\bin\make.bat %OSDKFILE%
GOTO End


::
:: Outputs an error message
::
:ErCfg
ECHO == ERROR ==
ECHO The Oric SDK was not configured properly
ECHO You should have a OSDK environment variable setted to the location of the SDK
IF "%OSDKBRIEF%"=="" PAUSE
GOTO End


:End
