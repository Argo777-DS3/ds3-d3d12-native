param([Parameter(Mandatory)][string[]]$Path)
# D-0343 (2026-12-07, lane A): a script past 60 KB split into dot-sourced pieces. For each piece: it parses alone; no break,
# continue, return or exit outside a loop, switch, function or script block of its own (a return would leave the piece, not the
# runner); no automatic variable whose value differs in a dot-sourced file ($MyInvocation, $PSCommandPath, $PSBoundParameters,
# $PSCmdlet, $args, $input; its step review's L3: $_, $PSItem, $this, $PSScriptRoot, and an exit anywhere, which would end the piece,
# not the runner). A use inside a block of the piece's own is printed as a note to check by hand. Prints each finding and « BAD <n> »; reads only.
$bad=0
foreach($p in $Path){
    $tokens=$null;$errors=$null
    $ast=[System.Management.Automation.Language.Parser]::ParseFile($p,[ref]$tokens,[ref]$errors)
    foreach($e in $errors){ "$p`:$($e.Extent.StartLineNumber) PARSE $($e.Message)"; $bad++ }
    $flow=$ast.FindAll({ param($n) $n -is [System.Management.Automation.Language.BreakStatementAst] -or $n -is [System.Management.Automation.Language.ContinueStatementAst] -or $n -is [System.Management.Automation.Language.ReturnStatementAst] -or $n -is [System.Management.Automation.Language.ExitStatementAst] },$true)
    foreach($f in $flow){
        $isLoopy=$f -is [System.Management.Automation.Language.BreakStatementAst] -or $f -is [System.Management.Automation.Language.ContinueStatementAst]
        $q=$f.Parent; $ok=$false
        while($q -and $q -ne $ast){
            if($isLoopy -and ($q -is [System.Management.Automation.Language.LoopStatementAst] -or $q -is [System.Management.Automation.Language.SwitchStatementAst])){ $ok=$true; break }
            if(-not ($f -is [System.Management.Automation.Language.ExitStatementAst]) -and ($q -is [System.Management.Automation.Language.FunctionDefinitionAst] -or $q -is [System.Management.Automation.Language.ScriptBlockExpressionAst])){ $ok=$true; break }
            $q=$q.Parent }
        if(-not $ok){ "$p`:$($f.Extent.StartLineNumber) FLOW $($f.Extent.Text)"; $bad++ }
    }
    $vars=$ast.FindAll({ param($n) $n -is [System.Management.Automation.Language.VariableExpressionAst] -and $n.VariablePath.UserPath -in 'MyInvocation','PSCommandPath','PSBoundParameters','PSCmdlet','args','input','_','PSItem','this','PSScriptRoot' },$true)
    foreach($v in $vars){
        $q=$v.Parent; $inner=$false
        while($q -and $q -ne $ast){ if($q -is [System.Management.Automation.Language.FunctionDefinitionAst] -or $q -is [System.Management.Automation.Language.ScriptBlockExpressionAst] -or ($q -is [System.Management.Automation.Language.CatchClauseAst] -and $v.VariablePath.UserPath -in '_','PSItem')){ $inner=$true; break }; $q=$q.Parent }
        if(-not $inner){ "$p`:$($v.Extent.StartLineNumber) AUTOVAR $($v.Extent.Text)"; $bad++ }
        else { "$p`:$($v.Extent.StartLineNumber) note: $($v.Extent.Text) inside a block (check by hand)" }
    }
}
"BAD $bad"
