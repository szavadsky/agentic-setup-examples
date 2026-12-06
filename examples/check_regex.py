import re

with open('graphproblem/FINAL_REPORT.md', 'r') as f:
    content = f.read()

pattern_code = r"\*\*`graphproblem/cpp/solver\.hpp`\*\*\n```cpp\n.*?\n```\n\n\*\*`graphproblem/cpp/solver\.cpp`\*\*\n```cpp\n.*?\n```\n\n\*\*Complexity Summary:\*\*"
match_code = re.search(pattern_code, content, flags=re.DOTALL)
print("Code match:", bool(match_code))

pattern_walkthrough = r"## Chapter 4: Example Walkthrough\n\nWe validate the Horn SAT approach against the `BasicReachability` test from `solver_test\.cpp`.*?## Global Bibliography"
match_walkthrough = re.search(pattern_walkthrough, content, flags=re.DOTALL)
print("Walkthrough match:", bool(match_walkthrough))
