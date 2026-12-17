# Return-probability curvature and stationary time reversal

Research note — 2026-12-17. Status: **PAPER_PROVED under explicit mathematical assumptions**. Lean, code replay, empirical replication and independent review: NOT_RUN. This mathematical note is not evidence for a biological or clinical claim.

## 1. Exact curvature and deterministic discretization error

Let Q be the generator of a finite time-homogeneous continuous-time Markov chain (row convention), P(t) = exp(tQ), and M = ||Q||_infinity (the induced maximum absolute row-sum norm). The matrix exponential series yields P'(0)=Q and P''(0)=Q^2. Thus if Q_ii is known and h>0,

$$\left|\frac{2(P_{ii}(h)-1-hQ_{ii})}{h^2}-(Q^2)_{ii}\right|\le \frac{hM^3e^{hM}}{3}.$$

Proof: by submultiplicativity the norm of the tail from order three onward is bounded by (hM)^3 exp(hM)/6, since (k+3)! >= 6 k! for k >= 0. Each entry is bounded by this matrix norm. Multiply by 2/h^2. This is a deterministic truncation bound only, not a sampling confidence interval. Measurement error in P_ii(h) is amplified by 2/h^2 and uncertainty in Q_ii by 2/h.

## 2. Direction cannot be recovered from all return curves

For a stationary distribution p_i>0, let D=diag(p). The stationary time-reversed row generator is Q_rev=D^(-1) Q^T D. The exponential series gives P_rev(t)=D^(-1)P(t)^T D and therefore P_rev,ii(t)=P_ii(t) for every i,t. Off-diagonal transition probabilities need not agree. Thus any observation model restricted to stationary probabilities and diagonal return probabilities cannot distinguish a generator from its stationary time reversal. A nonzero antisymmetric stationary edge current reverses sign.

For an explicit ring example with n>=3 and indices modulo n, use strictly positive fixed symmetric flux parameters s_i and unknown scalar j with |j|<min_i s_i. Set p_i Q_{i,i+1}=s_i+j and p_{i+1} Q_{i+1,i}=s_i-j, with row-sum-zero diagonal and no other transitions. Then p is stationary and Q(-j)=D^(-1)Q(j)^T D. The normalization chosen here makes the net oriented current 2j. The diagonal is Q_ii=-(s_{i-1}+s_i)/p_i and

$$(Q^2)_{ii}=Q_{ii}^2+\frac{s_{i-1}^2-j^2}{p_i p_{i-1}}+\frac{s_i^2-j^2}{p_i p_{i+1}}.$$

If p and s are known, any exact diagonal curvature identifies j^2 (positive coefficient of -j^2), not the sign of j. In this restricted model the dimensionless stationary entropy production rate sum over unoriented ring edges of
2j log((s_i+j)/(s_i-j)) is even in j, so the identified magnitude also identifies this rate. It does not identify arbitrary generators, arbitrary entropy production, or empirical cellular dynamics. A directed observable could break the reversal symmetry.

## Empirical boundary

Public-data melanoma replication remains NOT_RUN: no suitable raw transition matrix, matched state definitions, sampling uncertainty or independent data replay was established in this research step. Do not infer a biological transition rate, therapeutic effect, or empirical validation from this mathematical identity.

Background: standard finite CTMC semigroup and stationary reversal (J. R. Norris, *Markov Chains*, Cambridge University Press, 1997); related existing repository work [PR #116](https://github.com/inaciovasquez2020/biological-friction-framework/pull/116) and [PR #117](https://github.com/inaciovasquez2020/biological-friction-framework/pull/117). This note is not a fresh verification of those PRs or an enlargement of their scope.

Base revision inspected: `e0e06e4cb8b8a1162ab8b1c9d30585b2a826325e` (remote main at preparation; no local checkout inspected).
