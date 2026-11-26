# Run from repo root:  powershell -ExecutionPolicy Bypass -File tests/run_all.ps1
$f = 0
function Chk($n, $ok) { if ($ok) { "PASS  $n" } else { "FAIL  $n"; $script:f++ } }
$lib = "src/environment.cpp","src/type.cpp","src/loader.cpp","src/robot.cpp","src/Request.cpp"

g++ -std=c++11 -Wall -Isrc src/*.cpp -o rescue.exe
Chk "build" ($LASTEXITCODE -eq 0)

g++ -std=c++11 -Isrc tests/scratch_rules.cpp src/sim_rules.cpp -o t_rules.exe
Chk "rules 26 checks" (-not ((.\t_rules.exe | Out-String) -match "  FAIL"))
g++ -std=c++11 -Isrc tests/scratch_pending.cpp src/pending.cpp -o t_pending.exe
Chk "pending 24 checks" (-not ((.\t_pending.exe | Out-String) -match "  FAIL"))
g++ -std=c++11 -Isrc tests/scratch_env.cpp $lib -o t_env.exe
Chk "environment checks (pathTo order)" (-not ((.\t_env.exe | Out-String) -match "  FAIL"))

$o = .\rescue.exe data/scenario_provided.txt | Out-String
Chk "provided 60/60, 0 remaining" ($o -match "requests completed\s*:\s*60" -and $o -match "remaining\s*:\s*0")
Copy-Item log.txt log_a.txt -Force
.\rescue.exe data/scenario_provided.txt > $null
Chk "determinism (identical logs)" ($null -eq (Compare-Object (Get-Content log_a.txt) (Get-Content log.txt)))
Remove-Item log_a.txt -Force

.\rescue.exe data/scenario_reroute.txt > $null
Chk "mid-travel reroute" ((Get-Content log.txt -Raw) -match "REROUTE new_cost=30")
.\rescue.exe data/scenario_charging.txt > $null
Chk "charging cycle" ((Get-Content log.txt -Raw) -match "RECHARGE battery=20")
Chk "stress 140/140" ((.\rescue.exe data/scenario_stress.txt | Out-String) -match "requests completed\s*:\s*140")

foreach ($n in "location","urgency","category","battery","eventtime") {
  Chk "reject invalid_$n" ((.\rescue.exe "data/invalid_$n.txt" 2>&1 | Out-String) -match "INVALID|Line \d+")
}

""
if ($f -eq 0) { "ALL TESTS PASSED" } else { "$f FAILURE(S)" }