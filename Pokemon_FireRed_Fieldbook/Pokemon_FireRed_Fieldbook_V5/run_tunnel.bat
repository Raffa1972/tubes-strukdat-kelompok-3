@echo off
where cloudflared >nul 2>nul
if errorlevel 1 (
  if exist "%ProgramFiles(x86)%\cloudflared\cloudflared.exe" (
    "%ProgramFiles(x86)%\cloudflared\cloudflared.exe" tunnel --url http://127.0.0.1:8080
  ) else (
    echo cloudflared not found. Install it and reopen this terminal.
  )
) else (
  cloudflared tunnel --url http://127.0.0.1:8080
)
pause
