# CSE4300 Final Project: Scheduler Lab

Scheduler Lab helps you learn how a computer decides which process gets the CPU next. The site has two pages:

- **Puzzles** (`/#puzzles`): Schedule tasks by hand in eight levels.
- **Simulator** (`/#simulator`): Enter your own processes and compare five schedulers. The simulations run in C++.

## Run it

You need a C++17 compiler (`g++`) and Node.js (20.19+ in the 20.x series, or 22.12+).

Run these commands from the project folder on macOS or Linux:

```sh
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o sim
npm install
npm run dev
```

Then open the address Vite prints. Run the `g++` command again whenever you change the C++ code.

Custom simulations only work while `npm run dev` is running. They do not work with `npm run build` or `npm run preview`.

To run the C++ demo without the website, use `./sim`.

## Puzzles

1. Read the goal and choose a scheduler.
2. Click a ready task or drag it onto the timeline.
3. Finish the timeline to see how the schedulers compare.

A perfect solve uses a scheduler that best fits the goal, with no mistakes or hints. Your progress is saved in the browser.

The puzzles use the first four schedulers below. Their rules are written in JavaScript, separately from the C++ simulator.

## Schedulers

| Scheduler | What runs next | Can interrupt a running process? |
|---|---|---|
| FIFO | The process that arrived first | No |
| SJF (called SJCF in the puzzles) | The process with the shortest total CPU time | No |
| SRTCF | The process with the least time left | Yes |
| Round Robin | The next process in line, for up to one time slice | Yes |
| Priority (custom simulations only) | The process with the highest priority number | No |

## Custom simulations

Enter 1 to 20 processes, using whole numbers:

| Input | Meaning | Allowed values |
|---|---|---|
| Arrival | When the process arrives | 0 to 1000 |
| Burst | How much CPU time it needs | 1 to 100 |
| Priority | Higher numbers run first | 0 to 100 |
| Round Robin time slice | The longest turn a process gets | 1 to 100 |

Time is measured in ticks. For each average below, lower is better:

- **Turnaround:** finish time minus arrival time
- **Response:** first start time minus arrival time
- **Wait:** turnaround minus burst

## Project files

| Location | Contents |
|---|---|
| `src/`, `include/` | C++ simulator and schedulers |
| `frontend/main.jsx`, `frontend/Header.jsx` | Page switching and navigation |
| `frontend/App.jsx` | Puzzle screen |
| `frontend/scheduler.js`, `frontend/workload.js` | Puzzle rules and levels |
| `frontend/Simulator.jsx`, `frontend/Results.jsx` | Custom simulation form and results |
| `vite.config.js` | Connects the website to the C++ simulator through `/api/simulate` |
