# Design & Analysis of Algorithms — Portfolio

**Student:** Ankit Kumar  
**Roll No.:** 631  
**USN:** 01FE25BCS386  
**Semester:** 3rd Semester  
**Course:** Design and Analysis of Algorithms (DAA)

## Contents

- `index.html` — Student profile and navigation hub
- `theory/` — **Part A: Theory** (7 algorithmic analysis modules)
- `lab/` — **Part B: Lab** (6 C++17 implementations, test suites, and benchmark charts)
- `cpp/` — Standalone C++17 source files (`01_strassen.cpp` – `06_tsp_branch_bound.cpp`) and observed timings (`results.txt`)
- `assets/` — Shared stylesheet (`style.css`) and client utilities (`main.js`)

## Local Preview & Benchmarks

Open `index.html` in any browser to view the site. To re-run any C++17 benchmark:

```bash
g++ -std=c++17 -O2 cpp/01_strassen.cpp -o strassen && ./strassen
```
