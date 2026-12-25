@echo off
rem Creatures 2 Update Pack Installer (Windows 98 / Windows 2000 compatible)
rem Usage: run from inside the addons folder:
rem   install_addons.bat "C:\Program Files\Creatures 2"

if "%1"=="" goto usage

echo Installing Creatures 2 Update Pack data into %1 ...

if not exist "%1\Backup" mkdir "%1\Backup"
if exist "%1\Eggs\hm52.egg" move "%1\Eggs\hm52.egg" "%1\Backup\"
if exist "%1\Eggs\hf52.egg" move "%1\Eggs\hf52.egg" "%1\Backup\"
if exist "%1\Eggs\im52.egg" move "%1\Eggs\im52.egg" "%1\Backup\"
if exist "%1\Eggs\if52.egg" move "%1\Eggs\if52.egg" "%1\Backup\"
if exist "%1\Eggs\jm52.egg" move "%1\Eggs\jm52.egg" "%1\Backup\"
if exist "%1\Eggs\jf52.egg" move "%1\Eggs\jf52.egg" "%1\Backup\"
if exist "%1\Eggs\hm54.egg" move "%1\Eggs\hm54.egg" "%1\Backup\"
if exist "%1\Eggs\hf54.egg" move "%1\Eggs\hf54.egg" "%1\Backup\"
if exist "%1\Eggs\im54.egg" move "%1\Eggs\im54.egg" "%1\Backup\"
if exist "%1\Eggs\if54.egg" move "%1\Eggs\if54.egg" "%1\Backup\"
if exist "%1\Eggs\jm54.egg" move "%1\Eggs\jm54.egg" "%1\Backup\"
if exist "%1\Eggs\jf54.egg" move "%1\Eggs\jf54.egg" "%1\Backup\"
if exist "%1\Objects\Cage Swing.cob" move "%1\Objects\Cage Swing.cob" "%1\Backup\"

copy "official_updates\Eden.sfc" "%1\"
copy "official_updates\allchemicals.str" "%1\"
xcopy "official_updates\Eggs\*.*" "%1\Eggs\" /S /E /I
xcopy "official_updates\Genetics\*.*" "%1\Genetics\" /S /E /I
xcopy "official_updates\Images\*.*" "%1\Images\" /S /E /I
xcopy "official_updates\Objects\*.*" "%1\Objects\" /S /E /I

xcopy "life_kit_1\Body Data\*.*" "%1\Body Data\" /S /E /I
xcopy "life_kit_1\Eggs\*.*" "%1\Eggs\" /S /E /I
xcopy "life_kit_1\Genetics\*.*" "%1\Genetics\" /S /E /I
xcopy "life_kit_1\Images\*.*" "%1\Images\" /S /E /I
xcopy "life_kit_1\Objects\*.*" "%1\Objects\" /S /E /I
xcopy "life_kit_1\Life Kit 1 Help\*.*" "%1\Life Kit 1 Help\" /S /E /I

xcopy "life_kit_2\Body Data\*.*" "%1\Body Data\" /S /E /I
xcopy "life_kit_2\Genetics\*.*" "%1\Genetics\" /S /E /I
xcopy "life_kit_2\Images\*.*" "%1\Images\" /S /E /I
xcopy "life_kit_2\Objects\*.*" "%1\Objects\" /S /E /I
xcopy "life_kit_2\Sounds\*.*" "%1\Sounds\" /S /E /I
xcopy "life_kit_2\Help\*.*" "%1\Help\" /S /E /I
copy "life_kit_2\Pigeon Monitor.exe" "%1\"

xcopy "bony_grendels\Body Data\*.*" "%1\Body Data\" /S /E /I
xcopy "bony_grendels\Creatures\*.*" "%1\Creatures\" /S /E /I
xcopy "bony_grendels\Eggs\*.*" "%1\Eggs\" /S /E /I
xcopy "bony_grendels\Genetics\*.*" "%1\Genetics\" /S /E /I
xcopy "bony_grendels\Images\*.*" "%1\Images\" /S /E /I
xcopy "bony_grendels\Objects\*.*" "%1\Objects\" /S /E /I

echo Done! Copy the 15 rebuilt .exe files from your build folder into %1
echo to finish installing the full Creatures 2 Update Pack.
goto end

:usage
echo Usage: install_addons.bat "C:\Program Files\Creatures 2"
echo Run this script from inside the addons folder.

:end
