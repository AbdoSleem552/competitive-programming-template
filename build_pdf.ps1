# build_pdf.ps1
# This script creates a temporary build directory, copies the project there,
# modifies the .cpp files to fix the empty-line indent guides, builds the PDF,
# and copies the final PDF back to the root folder.
# This prevents modifying your tracked .cpp files.

param([string]$RootDir = $PSScriptRoot)

$TempDir = Join-Path $RootDir ".temp_build"

Write-Host "1. Copying project to $TempDir..." -ForegroundColor Cyan
# Create temp dir if not exists
if (-not (Test-Path $TempDir)) {
    New-Item -ItemType Directory -Path $TempDir | Out-Null
}

# Copy files using robocopy (fast and handles exclusions easily)
$roboArgs = @(
    $RootDir,
    $TempDir,
    "/MIR",
    "/XD", ".git", ".temp_build",
    "/XF", "*.pdf", "*.ps1"
)
& robocopy $roboArgs | Out-Null
# robocopy exit codes: 0-7 are success statuses. We ignore the output.

function Get-IndentLevel {
    param([string]$Line)
    if ($Line -match '^( +)') { return $Matches[1].Length }
    return 0
}

function Fix-EmptyLines {
    param([string]$FilePath)
    $lines = [System.IO.File]::ReadAllLines($FilePath)
    $modified = $false
    $result = @()

    for ($i = 0; $i -lt $lines.Count; $i++) {
        $line = $lines[$i]
        if ($line.Trim() -eq '' -or $line.Trim() -eq '(*@{}@*)') {
            $prevIndent = 0
            for ($p = $i - 1; $p -ge 0; $p--) {
                $t = $lines[$p].Trim()
                if ($t -ne '' -and $t -ne '(*@{}@*)') {
                    $prevIndent = Get-IndentLevel $lines[$p]; break
                }
            }
            $nextIndent = 0
            for ($n = $i + 1; $n -lt $lines.Count; $n++) {
                $t = $lines[$n].Trim()
                if ($t -ne '' -and $t -ne '(*@{}@*)') {
                    $nextIndent = Get-IndentLevel $lines[$n]; break
                }
            }
            $target = [Math]::Min($prevIndent, $nextIndent)
            $target = $target - ($target % 4)

            if ($target -gt 0) {
                $newLine = (' ' * $target) + '(*@{}@*)'
            } else {
                $newLine = ''
            }
            if ($line -ne $newLine) { $modified = $true }
            $result += $newLine
        } else {
            $result += $line
        }
    }

    if ($modified) {
        $raw = [System.IO.File]::ReadAllText($FilePath)
        $le = if ($raw -match "`r`n") { "`r`n" } else { "`n" }
        $output = $result -join $le
        if ($raw.EndsWith($le)) { $output += $le }
        [System.IO.File]::WriteAllText($FilePath, $output)
    }
}

Write-Host "2. Pre-processing .cpp files in temp folder..." -ForegroundColor Cyan
$cppFiles = Get-ChildItem -Path $TempDir -Recurse -Include "*.cpp"
foreach ($file in $cppFiles) {
    Fix-EmptyLines -FilePath $file.FullName
}

Write-Host "3. Building PDF with pdflatex..." -ForegroundColor Cyan
Push-Location $TempDir
# Run pdflatex (you might need to run it twice if TOC gets out of sync, but usually once is fine if auxiliary files were copied)
& pdflatex -interaction=nonstopmode template.tex | Out-Null
Pop-Location

Write-Host "4. Copying generated PDF back to root..." -ForegroundColor Cyan
if (Test-Path "$TempDir\template.pdf") {
    Copy-Item -Path "$TempDir\template.pdf" -Destination "$RootDir\template.pdf" -Force
    Write-Host "Done! template.pdf has been updated successfully." -ForegroundColor Green
} else {
    Write-Host "Error: PDF generation failed. Check $TempDir\template.log for details." -ForegroundColor Red
}
