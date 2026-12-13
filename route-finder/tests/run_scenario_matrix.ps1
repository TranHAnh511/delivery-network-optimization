$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot;$caseDir=Join-Path $PSScriptRoot 'scenario_cases';$resultDir=Join-Path $root 'test_results'
New-Item -ItemType Directory -Force $caseDir,$resultDir|Out-Null
$exe=Join-Path $resultDir 'route_finder.exe';$totalWatch=[Diagnostics.Stopwatch]::StartNew()
& g++ -std=c++17 -Wall -Wextra -O2 (Join-Path $root 'main.cpp') (Join-Path $root 'route_finder.cpp') -o $exe
if($LASTEXITCODE){throw 'GCC C++17 build failed'}
$sizes=@(1,10,1000,10000,100000)
$names=@('BFS normal','BFS shortest edge count','BFS no path','BFS start equals target','DFS connected chain','DFS disconnected graph','DFS start equals target','DFS graph with no edges','Dijkstra large edge weight','Dijkstra longer but lighter route','Dijkstra zero weight','Dijkstra multiple optimal routes','Dijkstra no path','Dijkstra start equals target','Single vertex and no edges','Negative weight','Vertex outside range','Invalid algorithm choice','Invalid start vertex','Invalid destination vertex','Parallel edges','Self-loop edges','Branching graph','Dijkstra total overflow')
$manifest=[Collections.Generic.List[object]]::new();$report=[Collections.Generic.List[string]]::new();$passed=0
function Test-ReturnedPath($inputPath,$stdout){
  $lines=[IO.File]::ReadAllLines($inputPath);$header=$lines[0].Split(' ');$m=[int]$header[1]
  $choice=[int]$lines[$m+1];$start=[int]$lines[$m+2];$target=[int]$lines[$m+3]
  $weights=@{}
  for($i=1;$i -le $m;$i++){$parts=$lines[$i].Split(' ');$u=[int]$parts[0];$v=[int]$parts[1];$w=[long]$parts[2];$key="$u,$v";$reverse="$v,$u";if(-not $weights.ContainsKey($key) -or $w -lt $weights[$key]){$weights[$key]=$w;$weights[$reverse]=$w}}
  $match=[regex]::Match($stdout,'Duong di:\s*([0-9]+(?:\s*->\s*[0-9]+)*)')
  if(-not $match.Success){return $false}
  $vertices=@([regex]::Matches($match.Groups[1].Value,'\d+')|ForEach-Object {[int]$_.Value})
  if($vertices.Count -eq 0 -or $vertices[0] -ne $start -or $vertices[-1] -ne $target){return $false}
  [long]$cost=0
  for($i=0;$i -lt $vertices.Count-1;$i++){$key="$($vertices[$i]),$($vertices[$i+1])";if(-not $weights.ContainsKey($key)){return $false};$cost += [long]$weights[$key]}
  if($choice -eq 1){$valueMatch=[regex]::Match($stdout,'So canh:\s*(\d+)');return $valueMatch.Success -and [int]$valueMatch.Groups[1].Value -eq ($vertices.Count-1)}
  if($choice -eq 3){$valueMatch=[regex]::Match($stdout,'Tong trong so:\s*(\d+)');return $valueMatch.Success -and [long]$valueMatch.Groups[1].Value -eq $cost}
  return $false
}
for($scenario=1;$scenario -le 24;$scenario++){
 for($level=0;$level -lt 5;$level++){
  $n=[int]$sizes[$level];if($scenario -eq 15){$n=1};if($n -lt 2 -and $scenario -in @(2,3,9,10,13,16,17,19,20,21)){$n=2};if($scenario -eq 6 -and $n -lt 3){$n=3};if($scenario -eq 12 -and $n -lt 4){$n=4};if($scenario -eq 24 -and $n -lt 3){$n=3}
  $edges=[Collections.Generic.List[string]]::new();$algo=1;$s=1;$t=$n;$type='path';$expected='';$m=0
  switch($scenario){
   {$_ -in @(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24)} {
    if($_ -eq 1 -or $_ -eq 9 -or $_ -eq 11 -or $_ -eq 16 -or $_ -eq 20){for($i=1;$i -lt $n;$i++){$w=1;if($_ -eq 9 -and $level -eq 4){$w=0};if($_ -eq 9 -and $i -eq ($n-1)){$w=if($level -eq 4){[long]::MaxValue}else{[long]::Parse('3000000000000000000')}};if($_ -eq 11){$w=0};if($_ -eq 16 -and $i -eq ($n-1)){$w=-1};$edges.Add("$i $($i+1) $w")}}
    if($_ -eq 2){for($i=1;$i -lt $n;$i++){$edges.Add("$i $($i+1) 1")};if($n -gt 1){$edges.Add("1 $n 50")}}
    if($_ -eq 3 -or $_ -eq 13){$half=[math]::Floor($n/2);for($i=1;$i -lt $half;$i++){$edges.Add("$i $($i+1) 1")};for($i=$half+1;$i -lt $n;$i++){$edges.Add("$i $($i+1) 1")}}
    if($_ -eq 4 -or $_ -eq 7 -or $_ -eq 14 -or $_ -eq 15){$s=1;$t=1;if($_ -eq 7 -or $_ -eq 15){for($i=2;$i -le $n;$i++){$edges.Add("1 $i 1")}}}
    if($_ -eq 5){for($i=1;$i -lt $n;$i++){$edges.Add("$i $($i+1) 1")}}
    if($_ -eq 23){for($i=2;$i -le $n;$i++){$edges.Add("1 $i 1")}}
    if($_ -eq 6){if($n -ge 2){$edges.Add('1 2 1')};$t=$n}
    if($_ -eq 8){$t=$n}
    if($_ -eq 10){if($n -gt 1){$edges.Add("1 $n 100")};for($i=1;$i -lt $n;$i++){$edges.Add("$i $($i+1) 0")}}
    if($_ -eq 12){if($n -ge 3){$edges.Add('1 2 1');$edges.Add("2 $n 1");$edges.Add('1 3 1');$edges.Add("3 $n 1")}else{$edges.Add('1 2 2')}}
    if($_ -eq 17){$edges.Add("1 $($n+1) 1")}
    if($_ -eq 18 -or $_ -eq 19 -or $_ -eq 20){for($i=1;$i -lt $n;$i++){$edges.Add("$i $($i+1) 1")}}
    if($_ -eq 21){if($n -gt 1){$edges.Add('1 2 10');$edges.Add('1 2 1');for($i=2;$i -lt $n;$i++){$edges.Add("$i $($i+1) 1")}}}
    if($_ -eq 22){for($i=1;$i -le $n;$i++){$edges.Add("$i $i 0")};for($i=1;$i -lt $n;$i++){$edges.Add("$i $($i+1) 1")}}
    if($_ -eq 24){$edges.Add('1 2 6000000000000000000');$edges.Add("2 $n 6000000000000000000")}
    break
   }
  }
  $m=$edges.Count
  if($scenario -in @(5,6,7,8)){$algo=2}else{$algo=1}
  if($scenario -in @(9,10,11,12,13,14,16,24)){$algo=3}
  if($scenario -eq 18){$choice=9}else{$choice=$algo}
  if($scenario -eq 3 -or $scenario -eq 13){$type='unreachable';$expected='Khong ton tai duong di'}
  elseif($scenario -eq 8){if($n -eq 1){$type='dfs';$expected='Thu tu DFS:|Co duong di giua hai dinh.'}else{$type='dfs';$expected='Thu tu DFS: 1|Khong co duong di giua hai dinh.'}}
  elseif($scenario -in @(5,6,7)){$type='dfs';if($scenario -eq 6){$expected='Thu tu DFS: 1|Khong co duong di giua hai dinh.'}elseif($scenario -eq 7){$expected='Thu tu DFS: 1|Co duong di giua hai dinh.'}else{$expected='Thu tu DFS:|Co duong di giua hai dinh.'}}
  elseif($scenario -eq 16){$type='error';$expected='Canh khong hop le'}
  elseif($scenario -eq 17){$type='error';$expected='Canh khong hop le'}
  elseif($scenario -eq 18){$type='error';$expected='Lua chon khong hop le.'}
  elseif($scenario -eq 19){$type='error';$expected='Dinh bat dau khong hop le.';$s=0}
  elseif($scenario -eq 20){$type='error';$expected='Dinh dich khong hop le.';$t=$n+1}
  elseif($scenario -eq 24){$type='overflow';$expected='Tong trong so vuot qua mien bieu dien long long.'}
  else{$type='path';if($scenario -in @(1,2,4,15,21,22,23)){$count=if($scenario -eq 1){$n-1}elseif($scenario -eq 21 -or $scenario -eq 22){$n-1}elseif($scenario -eq 4 -or $scenario -eq 15){0}else{if($n -eq 1){0}else{1}};$expected="So canh: $count"}elseif($scenario -in @(9,10,11,12,14)){$dist=if($scenario -eq 9 -and $level -eq 4){[long]::MaxValue}elseif($scenario -eq 9){[long]::Parse('3000000000000000000') + [long]($n-2)}elseif($scenario -eq 10 -or $scenario -eq 11){0}elseif($scenario -eq 12){2}else{0};$expected="Tong trong so: $dist"}}
  $inputFile=Join-Path $caseDir ("S{0:D2}_L{1}_{2}.in" -f $scenario,($level+1),$n)
  $writer=[IO.StreamWriter]::new($inputFile,$false,[Text.UTF8Encoding]::new($false));try{$writer.WriteLine("$n $m");foreach($edge in $edges){$writer.WriteLine($edge)};$writer.WriteLine($choice);$writer.WriteLine($s);$writer.WriteLine($t)}finally{$writer.Dispose()}
  $expectedFile=[IO.Path]::ChangeExtension($inputFile,'.expected.txt');Set-Content $expectedFile $expected -Encoding utf8
  $manifest.Add([pscustomobject]@{scenario=$names[$scenario-1];level=$level+1;vertices=$n;edges=$m;input_file=[IO.Path]::GetFileName($inputFile);expected_file=[IO.Path]::GetFileName($expectedFile);check=$type;expected=$expected})
  $watch=[Diagnostics.Stopwatch]::StartNew();$psi=[Diagnostics.ProcessStartInfo]::new();$psi.FileName=$exe;$psi.UseShellExecute=$false;$psi.RedirectStandardInput=$true;$psi.RedirectStandardOutput=$true;$psi.RedirectStandardError=$true;$p=[Diagnostics.Process]::new();$p.StartInfo=$psi;$null=$p.Start();$p.StandardInput.Write([IO.File]::ReadAllText($inputFile));$p.StandardInput.Close();$stdout=$p.StandardOutput.ReadToEnd();$stderr=$p.StandardError.ReadToEnd();$p.WaitForExit();$watch.Stop();$combined=$stdout+$stderr
  if($type -eq 'error'){$ok=$p.ExitCode -ne 0 -and $combined.Contains($expected)}elseif($type -eq 'unreachable'){$ok=$p.ExitCode -eq 0 -and $stdout.Contains($expected)}elseif($type -eq 'overflow'){$ok=$p.ExitCode -ne 0 -and $stdout.Contains($expected)}elseif($type -eq 'dfs'){$parts=$expected.Split('|');$ok=$p.ExitCode -eq 0 -and $stdout.Contains($parts[0]) -and $stdout.Contains($parts[1])}else{$ok=$p.ExitCode -eq 0 -and $stdout.Contains($expected) -and (Test-ReturnedPath $inputFile $stdout)}
  if($ok){$passed++;$report.Add("PASS S$('{0:D2}' -f $scenario)-L$($level+1) V=$n E=$m ($($watch.Elapsed.TotalSeconds.ToString('F3'))s)")}else{$excerpt=$combined.Substring(0,[Math]::Min(500,$combined.Length));$report.Add("FAIL S$('{0:D2}' -f $scenario)-L$($level+1) V=$n E=$m expected=[$expected] exit=$($p.ExitCode) output=[$excerpt]")}
 }
}
ConvertTo-Json -InputObject @($manifest) -Depth 5 | Set-Content (Join-Path $PSScriptRoot 'scenario_test_manifest.json') -Encoding utf8
$totalWatch.Stop();$report.Add('');$report.Add("PASS: $passed/$($manifest.Count)");$report.Add("FAIL: $($manifest.Count-$passed)/$($manifest.Count)");$report.Add("Elapsed (build + tests): $($totalWatch.Elapsed.TotalSeconds.ToString('F3')) seconds");$report.Add('Compiler: g++ -std=c++17 -Wall -Wextra -O2');$report.Add("Inputs and expectations: $caseDir")
$text=$report -join "`n";Set-Content (Join-Path $resultDir 'scenario_matrix_report.txt') $text -Encoding utf8;Write-Output $text;if($passed -ne 120){exit 1}
