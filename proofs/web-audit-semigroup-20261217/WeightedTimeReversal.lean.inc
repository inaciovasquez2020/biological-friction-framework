
namespace BFF.HiddenDissipation

open scoped Matrix
open NormedSpace

section Weighted

variable {ι : Type*} [Fintype ι] [DecidableEq ι]

noncomputable def weightsUnit (p : ι → ℝ) (hp : ∀ i, p i ≠ 0) :
    (Matrix ι ι ℝ)ˣ where
  val := Matrix.diagonal p
  inv := Matrix.diagonal (fun i => (p i)⁻¹)
  val_inv := by
    rw [Matrix.diagonal_mul_diagonal]
    have h : (fun i => p i * (p i)⁻¹) = fun _ => (1 : ℝ) := by
      funext i
      exact mul_inv_cancel₀ (hp i)
    rw [h, Matrix.diagonal_one]
  inv_val := by
    rw [Matrix.diagonal_mul_diagonal]
    have h : (fun i => (p i)⁻¹ * p i) = fun _ => (1 : ℝ) := by
      funext i
      exact inv_mul_cancel₀ (hp i)
    rw [h, Matrix.diagonal_one]

noncomputable def weightedReverse (p : ι → ℝ) (A : Matrix ι ι ℝ) :
    Matrix ι ι ℝ :=
  Matrix.diagonal (fun i => (p i)⁻¹) * A.transpose * Matrix.diagonal p

theorem weightedReverse_apply (p : ι → ℝ) (A : Matrix ι ι ℝ) (i k : ι) :
    weightedReverse p A i k = (p i)⁻¹ * A k i * p k := by
  simp only [weightedReverse, Matrix.mul_diagonal, Matrix.diagonal_mul,
    Matrix.transpose_apply]

theorem exp_weighted_reverse (p : ι → ℝ) (hp : ∀ i, p i ≠ 0)
    (A : Matrix ι ι ℝ) :
    exp (weightedReverse p A) = weightedReverse p (exp A) := by
  let U := weightsUnit p hp
  change exp ((↑(U⁻¹) : Matrix ι ι ℝ) * A.transpose * (↑U : Matrix ι ι ℝ)) =
      (↑(U⁻¹) : Matrix ι ι ℝ) * (exp A).transpose * (↑U : Matrix ι ι ℝ)
  rw [Matrix.exp_units_conj', Matrix.exp_transpose]

theorem weightedReverse_smul (p : ι → ℝ) (A : Matrix ι ι ℝ) (t : ℝ) :
    weightedReverse p (t • A) = t • weightedReverse p A := by
  ext i k
  simp only [weightedReverse_apply, Matrix.smul_apply, smul_eq_mul]
  ring

theorem weightedReverse_diag (p : ι → ℝ) (hp : ∀ i, p i ≠ 0)
    (A : Matrix ι ι ℝ) (i : ι) :
    weightedReverse p A i i = A i i := by
  rw [weightedReverse_apply]
  calc
    (p i)⁻¹ * A i i * p i = A i i * ((p i)⁻¹ * p i) := by ring
    _ = A i i := by rw [inv_mul_cancel₀ (hp i), mul_one]

theorem semigroup_return_invariant (p : ι → ℝ) (hp : ∀ i, p i ≠ 0)
    (A : Matrix ι ι ℝ) (t : ℝ) (i : ι) :
    exp (t • weightedReverse p A) i i = exp (t • A) i i := by
  rw [← weightedReverse_smul, exp_weighted_reverse p hp, weightedReverse_diag p hp]

end Weighted

noncomputable def flipCurrent {n : ℕ} (X : RingModel n) : RingModel n :=
  { X with j := -X.j, j_bound := fun i => by simpa using X.j_bound i }

theorem generator_flip_current {n : ℕ} (X : RingModel n) :
    (generator (flipCurrent X) : Matrix (Fin (n+3)) (Fin (n+3)) ℝ) =
      weightedReverse X.p (generator X) := by
  ext i k
  have hn : (i = ringNext k) ↔ k = ringPrev i := by
    constructor
    · intro h
      calc
        k = ringPrev (ringNext k) := (ringPrev_next k).symm
        _ = ringPrev i := congrArg ringPrev h.symm
    · intro h
      rw [h, ringNext_prev]
  have hp : (i = ringPrev k) ↔ k = ringNext i := by
    constructor
    · intro h
      calc
        k = ringNext (ringPrev k) := (ringNext_prev k).symm
        _ = ringNext i := congrArg ringNext h.symm
    · intro h
      rw [h, ringPrev_next]
  have hd : (i = k) ↔ k = i := eq_comm
  have h1 :
      (if k = ringNext i then cw (flipCurrent X) i else 0) =
        (X.p i)⁻¹ * (if k = ringNext i then ccw X k else 0) * X.p k := by
    split_ifs with h
    · subst k
      simp only [cw, ccw, flipCurrent, ringPrev_next, forward, reverse]
      field_simp [ne_of_gt (X.p_pos i), ne_of_gt (X.p_pos (ringNext i))] <;> ring
    · ring
  have h2 :
      (if k = ringPrev i then ccw (flipCurrent X) i else 0) =
        (X.p i)⁻¹ * (if k = ringPrev i then cw X k else 0) * X.p k := by
    split_ifs with h
    · subst k
      simp only [cw, ccw, flipCurrent, forward, reverse]
      field_simp [ne_of_gt (X.p_pos i), ne_of_gt (X.p_pos (ringPrev i))] <;> ring
    · ring
  have h3 :
      (if k = i then exitRate (flipCurrent X) i else 0) =
        (X.p i)⁻¹ * (if k = i then exitRate X k else 0) * X.p k := by
    split_ifs with h
    · subst k
      rw [exitRate_eq, exitRate_eq]
      simp only [flipCurrent]
      field_simp [ne_of_gt (X.p_pos i)] <;> ring
    · ring
  rw [weightedReverse_apply]
  simp only [generator, hn, hp, hd]
  rw [h1, h2, h3]
  ring

theorem ring_semigroup_return_even {n : ℕ} (X : RingModel n) (t : ℝ)
    (i : Fin (n+3)) :
    exp (𝔸 := Matrix (Fin (n+3)) (Fin (n+3)) ℝ) (t • generator (flipCurrent X)) i i =
      exp (𝔸 := Matrix (Fin (n+3)) (Fin (n+3)) ℝ) (t • generator X) i i := by
  rw [generator_flip_current]
  exact semigroup_return_invariant X.p (fun i => ne_of_gt (X.p_pos i)) (generator X) t i

#print axioms weightedReverse_apply
#print axioms exp_weighted_reverse
#print axioms weightedReverse_smul
#print axioms weightedReverse_diag
#print axioms semigroup_return_invariant
#print axioms generator_flip_current
#print axioms ring_semigroup_return_even

end BFF.HiddenDissipation
