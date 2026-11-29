# scip-clang 0.4.0-fork.6: what changes and why

This fork release marks which of a class's `is_implementation` relationships
are DIRECT bases. The change is additive: no relationship is added or removed.

## Contents

| # | Change | Problem it fixes |
|---|---|---|
| 1 | `is_reference` set on the relationship to each direct base | Every ancestor looked like a direct base, so readers could not tell a parent from a grandparent or compute a true depth |
| 2 | Snapshot printer and tests | Makes the marker visible and tested |

---

## 1. Direct-base marker

**Before.** `TuIndexer::saveTagDecl` walks `bases()` transitively and adds a
`Relationship{is_implementation}` to EVERY ancestor (upstream behaviour since
sourcegraph/scip-clang#121). For `struct C : B {}; struct B : A {};` the class
`C` has relationships to `B` and `A`, both identical in shape. A reader
cannot tell the parent from the grandparent, so every descendant looks like
a depth-1 child of the root, and an IDE cannot show "extends B".

**After.** The relationship to each class that is an entry of the class's own
`bases()` also sets `is_reference`. Everything else is as before:
- The closure walk is unchanged, so the set of relationships is identical.
- A `scip.Relationship` has no role field. `is_reference` on a class target
  is free: scip-clang never set it there. Method overrides
  (`Derived::f` overriding `Base::f`) already set both flags, so a reader
  distinguishes the two cases by the kind of the symbol.

**Details worth reviewing.**
- **Resolution.** A base is resolved as the walk resolves it: through the
  canonical type (typedefs, using-aliases), or, for a template
  specialization type, through its templated decl. A dependent or
  unresolvable base is not marked (and was not walked before either).
- **Diamonds.** `D : B, C` with `C : B` marks both `B` and `C` as direct
  for `D`, because both are listed bases. Transitive reduction would lose
  `B`; this does not.
- **Specializations.** An explicit specialization shares the primary
  template's symbol, so a direct base through it marks that symbol.
- **Why not remove the transitive edges.** A reader with only part of the
  hierarchy (external library headers, a baseline repository, a failed TU)
  would lose every ancestor whose intermediate class has no rows. Keeping the
  closure preserves that recall.

**Risk.** Snapshots under `test/index` that print relationships change by
the added marker only. Readers that treat `is_reference` on a class target as
meaningless are unaffected.

## 2. Tests

`test/index/types/inheritance.cc` has chain, diamond and typedef'd-base
cases; the snapshot printer shows the marker on direct bases.
