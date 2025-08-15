@ECHO OFF

::The first loop checks if the previous files exist and if they do it deletes them before it runs again 
for /l %%a in (5, 1, 16) do (
  if exist "..\BitStreamFile_%%aBit.bin" (
     del "..\BitStreamFile_%%aBit.bin"
  )
)

::The second loop runs the compressor and decompressor for each value 5-16 and then renames the generated bitStreamFile afterwards
for /l %%b in (5, 1, 16) do (
    "../x64\Debug\Project2_Compressor.exe" %%b
    "../x64\Debug\Project2_Decompressor.exe"
    ren "..\BitStreamFile.bin" "BitStreamFile_%%bBit.bin"
)

pause 