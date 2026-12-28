$ErrorActionPreference = 'Stop'

$repoRoot = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$limboRoot = (Resolve-Path -LiteralPath (Join-Path $repoRoot 'games/build/standalone/Limbo')).Path
$cmakeFile = Join-Path $limboRoot 'CMakeLists.txt'
$buildDir = Join-Path $limboRoot 'build'
$canonicalExe = Join-Path $buildDir 'Limbo.exe'

if (-not (Test-Path -LiteralPath $cmakeFile -PathType Leaf)) {
    throw "CMakeLists.txt da build canonica do Limbo nao encontrado: $cmakeFile"
}

$processNames = @('Limbo.exe', 'ps4recomp.exe', 'cmake.exe', 'g++.exe', 'cc1plus.exe', 'ld.exe', 'collect2.exe')
$activeProcesses = @(Get-CimInstance Win32_Process | Where-Object {
    $_.Name -in $processNames -and $_.CommandLine -and
    $_.CommandLine.IndexOf($repoRoot, [System.StringComparison]::OrdinalIgnoreCase) -ge 0
})
if ($activeProcesses.Count -gt 0) {
    $names = ($activeProcesses | ForEach-Object { "$($_.Name) pid=$($_.ProcessId)" }) -join ', '
    throw "Build/runtime Ynix ativo; nada foi apagado: $names"
}

$activeSources = @{}
$cmakeText = Get-Content -LiteralPath $cmakeFile -Raw
foreach ($match in [regex]::Matches($cmakeText, 'recompiled_part_\d+\.cpp')) {
    $activeSources[$match.Value] = $true
}
if ($activeSources.Count -eq 0) {
    throw 'A lista ativa do CMake nao foi encontrada; limpeza cancelada.'
}

$boundary = $limboRoot.TrimEnd('\') + '\'
$staleSources = @(Get-ChildItem -LiteralPath $limboRoot -File -Filter 'recompiled_part_*.cpp' |
    Where-Object { -not $activeSources.ContainsKey($_.Name) })
$objDir = Join-Path $buildDir 'CMakeFiles/Limbo.dir'
$staleObjects = @()
if (Test-Path -LiteralPath $objDir -PathType Container) {
    $staleObjects = @(Get-ChildItem -LiteralPath $objDir -File -Filter 'recompiled_part_*.cpp.obj' |
        Where-Object { -not $activeSources.ContainsKey(($_.Name -replace '\.obj$', '')) })
}

foreach ($file in @($staleSources) + @($staleObjects)) {
    $resolved = (Resolve-Path -LiteralPath $file.FullName).Path
    if (-not $resolved.StartsWith($boundary, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "Arquivo fora da pasta canonica; limpeza cancelada: $resolved"
    }
}

foreach ($file in $staleSources) { Remove-Item -LiteralPath $file.FullName -Force }
foreach ($file in $staleObjects) { Remove-Item -LiteralPath $file.FullName -Force }

$otherExecutables = @()
if (Test-Path -LiteralPath $limboRoot -PathType Container) {
    $otherExecutables = @(Get-ChildItem -LiteralPath $limboRoot -File -Filter 'Limbo.exe' -Recurse |
        Where-Object { -not [string]::Equals($_.FullName, $canonicalExe, [System.StringComparison]::OrdinalIgnoreCase) })
}
foreach ($file in $otherExecutables) {
    $resolved = (Resolve-Path -LiteralPath $file.FullName).Path
    if (-not $resolved.StartsWith($boundary, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "Executavel fora da pasta canonica; limpeza cancelada: $resolved"
    }
    Remove-Item -LiteralPath $file.FullName -Force
}

$oldTestBuild = Join-Path $repoRoot 'ps4_lifted_plt_hle_test'
$removedOldTestFiles = 0
if (Test-Path -LiteralPath $oldTestBuild -PathType Container) {
    $oldFiles = @(Get-ChildItem -LiteralPath $oldTestBuild -Force)
    $expected = @('CMakeLists.txt', 'recompiled_main.cpp')
    if ($oldFiles.Count -eq 2 -and
        @($oldFiles | Where-Object { $_.PSIsContainer -or $_.Name -notin $expected }).Count -eq 0) {
        foreach ($file in $oldFiles) { Remove-Item -LiteralPath $file.FullName -Force }
        Remove-Item -LiteralPath $oldTestBuild -Force
        $removedOldTestFiles = 2
    } else {
        Write-Warning "Pasta de teste antiga preservada porque o conteudo mudou: $oldTestBuild"
    }
}

Write-Host "Arquivos gerados fora do CMake removidos: $($staleSources.Count) .cpp, $($staleObjects.Count) objetos."
Write-Host "Executaveis Limbo fora da build canonica removidos: $($otherExecutables.Count)."
Write-Host "Arquivos do teste antigo removidos: $removedOldTestFiles."
Write-Host "Build canonica preservada: $canonicalExe"
Write-Host 'Logs atuais preservados na mesma pasta da build.'
