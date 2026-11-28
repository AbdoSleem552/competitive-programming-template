# latex/build_pdf.ps1
# Copies the project to .temp_build, generates latex/template.tex from
# latex/catalog.yaml + latex/editions.yaml, preprocesses .cpp indent guides,
# builds the PDF, and copies the output PDF back to the root folder.
#
# USAGE:
#   .\latex\build_pdf.ps1                                      # full edition, default theme (modern_light -> template.pdf)
#   .\latex\build_pdf.ps1 -Edition contest                     # compact 2-col contest edition -> template-contest.pdf
#   .\latex\build_pdf.ps1 -Theme vscode_dark_modern            # full edition, specific theme
#   .\latex\build_pdf.ps1 -Edition contest -Theme modern_light # contest edition, specific theme
#   .\latex\build_pdf.ps1 -Theme list                          # show available themes

param(
    [string]$RootDir = (Split-Path -Parent $PSScriptRoot),
    [string]$Theme = "",
    [string]$Edition = "full"
)

$TempDir = Join-Path $RootDir ".temp_build"
$ThemesDir = Join-Path $PSScriptRoot "themes"

# ── Theme validation ────────────────────────────────────────────────
$availableThemes = (Get-ChildItem "$ThemesDir\*.tex" | ForEach-Object { $_.BaseName })

if ($Theme -eq "list") {
    Write-Host "`nAvailable themes:" -ForegroundColor Yellow
    foreach ($t in $availableThemes) {
        $desc = (Get-Content "$ThemesDir\$t.tex" -Head 1) -replace '^%\s*\S+\s*—?\s*', ''
        Write-Host "  • $t" -ForegroundColor Cyan -NoNewline
        if ($desc) { Write-Host "  $desc" -ForegroundColor DarkGray } else { Write-Host "" }
    }
    Write-Host ""
    return
}

if ($Theme -and $Theme -notin $availableThemes) {
    Write-Host "Error: Unknown theme '$Theme'." -ForegroundColor Red
    Write-Host "Available themes: $($availableThemes -join ', ')" -ForegroundColor Yellow
    return
}

Write-Host "1. Copying project to $TempDir..." -ForegroundColor Cyan
if (-not (Test-Path $TempDir)) {
    New-Item -ItemType Directory -Path $TempDir | Out-Null
}

$roboArgs = @(
    $RootDir,
    $TempDir,
    "/MIR",
    "/XD", ".git", ".temp_build", "_minted*", "*.data.minted", "dist", "cp_pygments_styles.egg-info",
    "/XF", "*.pdf", "*.ps1", "*.minted", "*.aux", "*.log", "*.toc", "*.out", "*.fls", "*.fdb_latexmk"
)
& robocopy $roboArgs | Out-Null

Write-Host "   Generating latex/template.tex (edition: $Edition)..." -ForegroundColor Cyan
& python "$TempDir\latex\scripts\generate_tex.py" --root $TempDir --edition $Edition --out "$TempDir\latex\template.tex"
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Failed to generate template.tex for edition '$Edition'." -ForegroundColor Red
    return
}

# ── Apply theme override (patches the temp copy only) ───────────────
$cppFmt = Join-Path $TempDir "latex\cpp_format.tex"
if ($Theme) {
    $content = [System.IO.File]::ReadAllText($cppFmt)
    $content = $content -replace '\\input\{(?:latex/)?themes/[^}]+\}', "\input{latex/themes/$Theme}"
    [System.IO.File]::WriteAllText($cppFmt, $content)
    Write-Host "   Theme: $Theme" -ForegroundColor Magenta
} else {
    $match = Select-String -Path $cppFmt -Pattern '\\input\{(?:latex/)?themes/([^}]+)\}'
    if ($match) {
        $currentTheme = $match.Matches[0].Groups[1].Value
        Write-Host "   Theme: $currentTheme (default)" -ForegroundColor DarkMagenta
    }
}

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
        $trimmed = $line.TrimStart(' ')
        $leadingSpaces = $line.Length - $trimmed.Length

        if ($trimmed.Trim() -eq '' -or $trimmed.Trim() -eq '@{}@') {
            $prevIndent = 0
            for ($p = $i - 1; $p -ge 0; $p--) {
                $t = $lines[$p].Trim()
                if ($t -ne '' -and $t -ne '@{}@') {
                    $prevIndent = Get-IndentLevel $lines[$p]; break
                }
            }
            $nextIndent = 0
            for ($n = $i + 1; $n -lt $lines.Count; $n++) {
                $t = $lines[$n].Trim()
                if ($t -ne '' -and $t -ne '@{}@') {
                    $nextIndent = Get-IndentLevel $lines[$n]; break
                }
            }
            $target = [Math]::Min($prevIndent, $nextIndent)
            $target = $target - ($target % 4)
            $numGuides = [int]($target / 4)

            if ($numGuides -gt 0) {
                $newLine = ('@\indentguide@' * $numGuides)
            } else {
                $newLine = ''
            }
            if ($line -ne $newLine) { $modified = $true }
            $result += $newLine
        } else {
            $target = $leadingSpaces - ($leadingSpaces % 4)
            $numGuides = [int]($target / 4)
            if ($numGuides -gt 0) {
                $newLine = ('@\indentguide@' * $numGuides) + (' ' * ($leadingSpaces % 4)) + $trimmed
            } else {
                $newLine = $line
            }
            if ($line -ne $newLine) { $modified = $true }
            $result += $newLine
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

$sw = [System.Diagnostics.Stopwatch]::StartNew()
Write-Host "2. Pre-processing .cpp files in temp folder..." -ForegroundColor Cyan
$cppFiles = Get-ChildItem -Path $TempDir -Recurse -Include "*.cpp"
foreach ($file in $cppFiles) {
    Fix-EmptyLines -FilePath $file.FullName
}
Write-Host "   Pre-processing took $($sw.Elapsed.TotalSeconds.ToString('0.0'))s" -ForegroundColor DarkCyan

$sw = [System.Diagnostics.Stopwatch]::StartNew()
Write-Host "3. Building PDF with pdflatex (Pass 1)..." -ForegroundColor Cyan
Push-Location $TempDir

$env:TEXSYSTEM = "miktex"
$env:TEXMF_OUTPUT_DIRECTORY = $TempDir

& pdflatex -shell-escape -interaction=nonstopmode latex/template.tex 2>$null | Out-Null
Write-Host "   Pass 1 took $($sw.Elapsed.TotalSeconds.ToString('0.0'))s" -ForegroundColor DarkCyan

Write-Host "3. Building PDF with pdflatex (Pass 2)..." -ForegroundColor Cyan
$sw.Restart()
& pdflatex -shell-escape -interaction=nonstopmode latex/template.tex 2>$null | Out-Null
Write-Host "   Pass 2 took $($sw.Elapsed.TotalSeconds.ToString('0.0'))s" -ForegroundColor DarkCyan

Write-Host "3. Building PDF with pdflatex (Pass 3 - Final TOC resolution)..." -ForegroundColor Cyan
$sw.Restart()
& pdflatex -shell-escape -interaction=nonstopmode latex/template.tex 2>$null | Out-Null
Write-Host "   Pass 3 took $($sw.Elapsed.TotalSeconds.ToString('0.0'))s" -ForegroundColor DarkCyan

Remove-Item Env:TEXSYSTEM -ErrorAction SilentlyContinue
Remove-Item Env:TEXMF_OUTPUT_DIRECTORY -ErrorAction SilentlyContinue

Pop-Location

$outName = & python -c "import yaml; print(yaml.safe_load(open(r'$RootDir\latex\editions.yaml', encoding='utf-8'))['$Edition']['output_name'])"
if (-not $outName) { $outName = "template.pdf" }
Write-Host "4. Copying generated PDF back to root ($outName)..." -ForegroundColor Cyan
if (Test-Path "$TempDir\template.pdf") {
    Copy-Item -Path "$TempDir\template.pdf" -Destination "$RootDir\$outName" -Force
    Write-Host "Done! $outName has been updated successfully." -ForegroundColor Green
} else {
    Write-Host "Error: PDF generation failed. Check $TempDir\template.log for details." -ForegroundColor Red
}
