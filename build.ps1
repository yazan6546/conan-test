# PowerShell build script for TensorFlow Lite project

# Create build directory if it doesn't exist
if (-not (Test-Path -Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
    Write-Host "Created 'build' directory"
}

# Navigate to build directory
Push-Location "build"

try {
    # Run CMake with Conan provider
    Write-Host "Running CMake configuration..."
    cmake -DCMAKE_PROJECT_TOP_LEVEL_INCLUDES="conan_provider.cmake" ..

    if ($LASTEXITCODE -eq 0) {
        Write-Host "CMake configuration successful!"

        # Build the project
        Write-Host "Building project..."
        cmake --build .

        if ($LASTEXITCODE -eq 0) {
            Write-Host "Build successful!"
        } else {
            Write-Host "Build failed!" -ForegroundColor Red
        }
    } else {
        Write-Host "CMake configuration failed!" -ForegroundColor Red
    }
}
finally {
    # Return to original directory
    Pop-Location
}

