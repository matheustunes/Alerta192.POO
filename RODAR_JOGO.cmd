@echo off
title Alerta192
cd /d "%~dp0"

echo Abrindo Alerta192...
echo.

if not exist assets\images\gameplay.png (
    echo AVISO: esta faltando assets\images\gameplay.png
    echo Coloque esse arquivo na pasta assets\images se quiser o fundo da fase.
    echo.
)

if exist Alerta192_GUI.exe (
    Alerta192_GUI.exe
    goto fim
)

if exist Alerta192_TDM.exe (
    Alerta192_TDM.exe
    goto fim
)

if exist Alerta192.exe (
    Alerta192.exe
    goto fim
)

echo Nenhum executavel do jogo foi encontrado.
echo.
pause
exit /b 1

:fim
echo.
echo O jogo foi fechado.
pause
