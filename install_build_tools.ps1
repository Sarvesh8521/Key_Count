# Install Ninja
winget install Ninja-build.Ninja --accept-package-agreements --accept-source-agreements

# Install Visual Studio 2022 Build Tools (Requires Administrator privileges)
Write-Host "Installing Visual Studio 2022 Build Tools with C++ workload..."
winget install Microsoft.VisualStudio.2022.BuildTools --exact --force --accept-package-agreements --accept-source-agreements --override "--quiet --wait --norestart --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"

Write-Host "Installation completed. Please restart your terminal before building."
