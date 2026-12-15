
$projectPath = $PSScriptRoot

Write-Host "Starting Traffic Route Simulator..." -ForegroundColor Green

# Start C++ Backend
Start-Process -FilePath "$projectPath\TrafficRouteWeb.exe" `
    -WorkingDirectory $projectPath

Start-Sleep -Seconds 2

# Open Frontend using Live Server
$frontendPath = "$projectPath\frontend\index.html"

Start-Process "http://127.0.0.1:5500/frontend/index.html"

Write-Host "Backend and Frontend started!" -ForegroundColor Green
