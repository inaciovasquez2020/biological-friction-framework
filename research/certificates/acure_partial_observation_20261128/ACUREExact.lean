import Lean

namespace ACUREExact

def B : Nat := 493 * 493 * 22
def A : Nat := 251 * 493 * 22
def C : Nat := 11935 * 22
def D : Nat := 9761 * 493

theorem denominator_positive : 0 < B := by
  decide

theorem trace_exact :
    22 * (A + D) = 31 * B := by
  decide

theorem determinant_exact :
    22 * A * D = 9 * B^2 + 22 * B * C := by
  decide

theorem eigenvalue_one :
    A * D + B^2 = (A + D)*B + B*C := by
  decide

theorem first_observation :
    493 * A = 251 * B := by
  decide

theorem second_observation :
    493 * (A^2 + B*C) = 152 * B^2 := by
  decide

theorem third_observation :
    2 * 493 * (A^3 + 2*A*B*C + B*C*D)
      = 223 * B^3 := by
  decide

theorem boundary_H_positive :
    502^2 < 986*304 := by
  decide

theorem boundary_G_positive :
    2*(502^2) + 986*223 <
      2*(986*304) + 502*304 := by
  decide

theorem boundary_F_zero :
    986*304 + 502*304 + 502*223 =
      502^2 + 986*223 + 304^2 := by
  decide

theorem threshold_linear
    (e q : Nat)
    (h : 496*e < 3*q) :
    37*e < q ∧
    179*e < 2*q ∧
    496*e < 3*q := by
  omega

end ACUREExact

#print axioms ACUREExact.denominator_positive
#print axioms ACUREExact.trace_exact
#print axioms ACUREExact.determinant_exact
#print axioms ACUREExact.eigenvalue_one
#print axioms ACUREExact.first_observation
#print axioms ACUREExact.second_observation
#print axioms ACUREExact.third_observation
#print axioms ACUREExact.boundary_H_positive
#print axioms ACUREExact.boundary_G_positive
#print axioms ACUREExact.boundary_F_zero
#print axioms ACUREExact.threshold_linear
