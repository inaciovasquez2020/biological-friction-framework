# Mac arithmetic verification receipt — 2026-11-28

Source reconstructed from the exact command supplied in chat; user reported successful execution. Remote copy is checked against the supplied command, not independently compared against the Mac file digest (digest values were not pasted). No claim of a fresh remote Lean run.

Lean (version 4.29.0, arm64-apple-darwin24.6.0, commit 98dc76e3c0a9b856c9b98726b713fb04fab16740, Release)

'ACUREExact.denominator_positive' does not depend on any axioms
'ACUREExact.trace_exact' does not depend on any axioms
'ACUREExact.determinant_exact' does not depend on any axioms
'ACUREExact.eigenvalue_one' does not depend on any axioms
'ACUREExact.first_observation' does not depend on any axioms
'ACUREExact.second_observation' does not depend on any axioms
'ACUREExact.third_observation' does not depend on any axioms
'ACUREExact.boundary_H_positive' does not depend on any axioms
'ACUREExact.boundary_G_positive' does not depend on any axioms
'ACUREExact.boundary_F_zero' does not depend on any axioms
'ACUREExact.threshold_linear' depends on axioms: [propext, Classical.choice, Quot.sound]

AXIOM_AUDIT := PASS_11_OF_11
ACUREExact.lean: OK
LEAN.log: OK
lean-toolchain: OK
LEAN_COMPILATION := PASS
DOWNLOADS := NONE
REPOSITORY_MODIFICATIONS := NONE

Scope: exact natural-number identities of the synthetic witness and a linear threshold inequality only. General box minimization, spectral characterization, probabilistic extinction and biological calibration are not formalized here. The rational initial expectation is not a deterministic integer population. Reproduce with installed Lean 4.29.0: lean ACUREExact.lean (no mathlib required). Inspect all 11 printed axiom reports. ACURE remains OPEN.
