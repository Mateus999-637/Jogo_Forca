# Jogo da Forca

Jogo da forca em C, com modo para dois jogadores (1v1 ou 1vCPU).

## Requisitos

- MinGW-w64 64-bit (GCC), compatível com a versão do libcurl
- cJSON (`cJSON.c` e `cJSON.h`) na pasta do projeto
- libcurl para MinGW-w64, com cabeçalhos e biblioteca para compilar
- DLL do libcurl copiada para junto do executável para rodá-lo
  - Exemplo de onde encontrá-la: `C:\curl\mingw\bin\libcurl-x64.dll`

## Para compilar

 terminal na pasta do projeto, muda os caminhos de exemplo para onde extraiu o mingw e o libcurl:

```powershell
$env:Path = "C:\MinGW\mingw64\bin;" + $env:Path
gcc forca.c cJSON.c -o forca.exe -I"C:\curl\include" -L"C:\curl\lib" -lcurl
```