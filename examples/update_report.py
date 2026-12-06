import re

with open('graphproblem/FINAL_REPORT.md', 'r') as f:
    content = f.read()

# 1. Replace the C++ code with actual file contents
pattern_code = r"\*\*`graphproblem/cpp/solver\.hpp`\*\*\n```cpp\n.*?\n```\n\n\*\*`graphproblem/cpp/solver\.cpp`\*\*\n```cpp\n.*?\n```\n\n\*\*Complexity Summary:\*\*"

# read the files to embed
with open('graphproblem/cpp/solver.hpp', 'r') as f_hpp:
    hpp_code = f_hpp.read().rstrip()
with open('graphproblem/cpp/solver.cpp', 'r') as f_cpp:
    cpp_code = f_cpp.read().rstrip()

replacement_code = f"""**`graphproblem/cpp/solver.hpp`**
```cpp
{hpp_code}
```

**`graphproblem/cpp/solver.cpp`**
```cpp
{cpp_code}
```

**Complexity Summary:**"""

content = re.sub(pattern_code, lambda m: replacement_code, content, flags=re.DOTALL)

# 2. Rewrite the Example Walkthrough section
pattern_walkthrough = r"## Chapter 4: Example Walkthrough\n\nWe validate the Horn SAT approach against the `BasicReachability` test from `solver_test\.cpp`.*?## Global Bibliography"

replacement_walkthrough = """## Chapter 4: Example Walkthrough

We validate the Horn SAT approach against the `BasicReachability` test from `solver_test.cpp`, which models the failing example from the problem definition and two successful variations.

**Graph Definition (0-indexed):**
- Node 0 (Mandatory): Updates A1, B1, C1, D1, E1
- Node 1 (Skippable): Updates A2, E2
- Node 2 (Skippable): Updates B2
- Node 3 (Mandatory): Updates D2

### Target 1: `{A2, B1, C1, D2, E1}` (Unreachable)
This is the impossible state from the problem description. A2 and E2 are introduced together in Node 1. If we want A2, we must apply Node 1, which also gives E2. But the target wants E1. So we must skip Node 1 to keep E1, but then we lose A2.

**Exact Horn Clauses Generated:**
*(Note: Constraint 3 clauses are omitted — each is subsumed by clause (1), since Node 0 is mandatory and belongs to every $S_c$.)*
- **Mandatory Constraints**: 
  1. $\\neg y_0$ (Node 0 is mandatory)
  2. $\\neg y_3$ (Node 3 is mandatory)
- **Component A** (Target A2): Node 0 provides A1 ($\\neq$ A2). Later nodes updating A: {1}.
  3. $y_0 \\lor \\neg y_1$ (If Node 1 is skipped, Node 0 must be skipped)
- **Component B** (Target B1): Node 2 provides B2 ($\\neq$ B1). Later nodes updating B: none.
  4. $y_2$ (Node 2 must be skipped)
- **Component D** (Target D2): Node 0 provides D1 ($\\neq$ D2). Later nodes updating D: {3}.
  5. $y_0 \\lor \\neg y_3$ (If Node 3 is skipped, Node 0 must be skipped)
- **Component E** (Target E1): Node 1 provides E2 ($\\neq$ E1). Later nodes updating E: none.
  6. $y_1$ (Node 1 must be skipped)

**Solver Resolution (Unit Propagation):**
1. From clause (6), $y_1$ is True (Node 1 is skipped).
2. From clause (4), $y_2$ is True (Node 2 is skipped).
3. Clause (5), $y_0 \\lor \\neg y_3$, is automatically satisfied because Node 3 is mandatory ($y_3 = \\text{False}$), making $\\neg y_3 = \\text{True}$.
4. Substitute $y_1 = \\text{True}$ into clause (3): $y_0 \\lor \\neg(\\text{True}) = y_0 \\lor \\text{False} = y_0$. Thus, $y_0$ must be True (Node 0 must be skipped).
5. However, clause (1) strictly enforces $\\neg y_0$ (Node 0 cannot be skipped).
6. This results in a direct contradiction ($y_0 \\land \\neg y_0$).
7. The solver correctly returns **UNSATISFIABLE** (or `-1` in the C++ implementation).

### Target 2: `{A2, B1, C1, D2, E2}` (Reachable at Node 3)
Here, the target wants E2 instead of E1.
- Node 1 provides E2, so clause (6) is no longer generated.
- Node 1 is not forced to be skipped.
- Node 2 is still forced to be skipped because it provides B2 ($\\neq$ B1).
- The minimum model sets $y_2 = \\text{True}$ and all other variables to False.
- The valid path is: Apply Node 0, Apply Node 1, Skip Node 2, Apply Node 3.
- The solver correctly returns **3**.

### Target 3: `{A1, B2, C1, D2, E1}` (Reachable at Node 3)
Here, the target wants A1, B2, and E1.
- Node 1 provides A2 ($\\neq$ A1) and E2 ($\\neq$ E1), so it must be skipped.
- Node 2 provides B2, which matches the target, so it is not forced to be skipped.
- The minimum model sets $y_1 = \\text{True}$ and all other variables to False.
- The valid path is: Apply Node 0, Skip Node 1, Apply Node 2, Apply Node 3.
- The solver correctly returns **3**.

## Global Bibliography"""

content = re.sub(pattern_walkthrough, lambda m: replacement_walkthrough, content, flags=re.DOTALL)

with open('graphproblem/FINAL_REPORT.md', 'w') as f:
    f.write(content)

print("Done")
