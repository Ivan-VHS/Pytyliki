This PR explains one coherent change to Pytyliki and the reason it belongs in the processor workstation.

## User or engineering goal
What task or engineering problem does this change solve? Describe the intended result, affected object and observable behavior.

## Smallest coherent change
Describe what is added, changed or removed and why this is the right boundary. Name the affected modules and public surfaces.

## Native implementation and contracts
- [ ] C11 interfaces, ownership, error behavior and side effects are documented where relevant.
- [ ] Memory bounds, arithmetic limits and resource lifetimes are handled.
- [ ] Platform-specific behavior and portable-core boundaries are clear.
- [ ] ABI changes are additive or explicitly versioned.
- [ ] Valid function pairs and representative composition chains are tested.
- [ ] Invalid combinations and boundary cases are tested or explicitly justified.
- [ ] No placeholder or duplicate function was added just to increase counts.

## Verification
List the exact CMake, CTest, CLI and platform commands that were run. Mark checks that were not run as pending; do not imply that CI has passed before it has.

- [ ] Unit and regression tests cover normal, negative and boundary cases.
- [ ] Integration or ABI tests cover affected consumers.
- [ ] CI checks pass on the supported platforms and runtimes.
- [ ] Documentation and examples match the actual implementation.

## Compatibility, safety and UX
Explain hardware access, permissions, input limits, persistence and unsupported behavior. Pytyliki remains within its declared processor-analysis and workstation boundary.

When the change affects a user interface:
- [ ] Navigation and actions are organized around the user's task and expected result.
- [ ] Keyboard access, visible focus, labels, contrast and responsive layout are checked.
- [ ] The project's visual tokens are used consistently and semantically.
- [ ] Platform limitations are stated accurately.

## Automation and integration
- [ ] No direct push to main and no force-push.
- [ ] Workflow permissions are least-privilege and jobs are bounded.
- [ ] Related PRs, repository contracts and dependencies are linked.
- [ ] Merge order for stacked or cross-repository work is stated.
- [ ] Rollback or recovery is clear.

## Evidence and limitations
List test commands, CI run links, measured results where relevant, and anything not implemented or not verified yet.
