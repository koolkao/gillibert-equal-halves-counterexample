import GillibertDisproof

/-!
Independent check. Run with `lake env lean Check.lean` after `lake build`.

The negation of Gillibert's Equal Halves conjecture, restated from the source text
(https://github.com/Gillibert/ConjecturesGillibert/blob/main/equal_halves_conjecture.tex) with
vertex-transitivity written out, is closed by `OMA.disproof`.
-/

open SimpleGraph in
theorem equal_halves_false :
    ¬ ∀ {V : Type} [Fintype V] (G : SimpleGraph V),
        G.Connected → (∀ u v : V, ∃ φ : G ≃g G, φ u = v) → Even (Fintype.card V) →
        ∃ A : Set V, A.Nonempty ∧ Aᶜ.Nonempty ∧
          (G.induce A).Connected ∧ (G.induce Aᶜ).Connected ∧
          Nonempty (G.induce A ≃g G.induce Aᶜ) :=
  OMA.disproof

#print axioms OMA.disproof
#print axioms equal_halves_false
