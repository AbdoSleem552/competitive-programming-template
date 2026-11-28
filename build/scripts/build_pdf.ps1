# build/scripts/build_pdf.ps1
# Thin Windows wrapper around build/scripts/build_pdf.py
#
# USAGE:
#   .\build\scripts\build_pdf.ps1                                      # full edition, default theme -> template.pdf
#   .\build\scripts\build_pdf.ps1 -Edition contest                     # compact 2-col contest edition -> template-contest.pdf
#   .\build\scripts\build_pdf.ps1 -Theme vscode_dark_modern            # full edition, specific theme
#   .\build\scripts\build_pdf.ps1 -Edition contest -Theme modern_light # contest edition, specific theme
#   .\build\scripts\build_pdf.ps1 -Theme list                          # show available themes

param(
    [string]$RootDir = (Split-Path -Parent (Split-Path -Parent $PSScriptRoot)),
    [string]$Theme = "",
    [string]$Edition = "full",
    [string]$Out = ""
)

$Builder = Join-Path $PSScriptRoot "build_pdf.py"

if ($Theme -eq "list") {
    & python $Builder --root $RootDir --list-themes
    exit $LASTEXITCODE
}

$pyArgs = @($Builder, "--root", $RootDir, "--edition", $Edition)
if ($Theme) { $pyArgs += @("--theme", $Theme) }
if ($Out)   { $pyArgs += @("--out", $Out) }

& python @pyArgs
exit $LASTEXITCODE
