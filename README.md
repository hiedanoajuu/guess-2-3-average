# Guess 2/3 of the Average
A strategic number-guessing game implemented in C, where players aim to guess 2/3 of the average of all guesses.

## Development
- Language: C with standard C library
- License: MIT, see `LICENSE`.

## Project Structure
```
guess-2-3-average/
├── src
│   ├── main.c          # Main game loop
│   ├── game.c          # Game initialization and management
│   ├── player.c        # Player initialization and input logic
│   ├── utils.c         # Utility implementations
│   └── log.c           # Logging implementation
├── include 
│   ├── game.h          # Main header file
│   ├── player.h        # Player type definitions
│   ├── utils.h         # Utility definitions
│   └── log.h           # Logging interface
├── LICENSE
├── Makefile
└── README.md 
```

## Compilation & Run

### Prerequisites
- Clang
- Make

### Build
```bash
make
```

### Run
```bash
./guess_game
```

## How to Play
1. Run the executable
2. Enter number of human and AI players (minimum 3 players total)
3. Each round:
    - Human players enter their guesses.
    - AI players automaticly calculate their moves.
    - Guesses, the target and scores are displayed.
4. Game ends when only 2 players remain or Nash equilibrium is reached.


## Game Rules
- Each player guesses a number between 0 and 100.
- The target number is calculated as **2/3 of the average** of all guesses.
- The player whose guess is **closest** to the target gains **+1 point**.
- The player whose guess is **farthest** to the target gets **-1 point**(-2 if score ≥ 4).
- Players are eliminated when their score reaches 0 or below.
- Game continues until only 2 players remain or Nash equilibrium is reached.

## Player Types
### 🤔 Human
Manual input each round.

### 💻 Bayes
- **Note:** The name "Bayes" is metaphorical - it doesn't actually use Bayesian algorithms.
- Uses iterative reasoning (2/3 of 2/3 of ... of previous average).
- Simulates bounded rationality.

### 🌪 Chaos
Behavior changes based on score:
* **High score (≥10)**: Stays close to previous closest guess.
* **Low score (≤2)**: Makes extreme guesses (0-10 or 90-100).
* **Moderate**: Random variations around previous closest.

### 🎯 Mule
- Fixes on quarter intervals (0, 25, 50, 75, 100).
- Adjusts guess based on previous average.

### 🦎 Anole
- Adapts previous closest guess.
- Moves towards previous target with small variations.

## Game Theory Background
This game demonstrates key concepts in:
- **Nash Equilibrium:** The theoretical optimal strategy where all players choose 0
- **Bounded Rationality:** How real players reason with limited steps
- **Iterated Reasoning:** "I think that you think that I think...
- **Behavioral Game Theory:** How different strategies compete

## Logging
The game automatically generates `game.log` with detailed information about:
- Player moves and scores
- Round-by-round statistics
- Final results and winner

## Customization
You can easily add new AI strategies by:
1. Adding a new type in `player.h`
2. Implementing the logic in `player.c`
3. Integrating it in `main.c`

## Contact Me
- Github: [@hiedanoajuu](https://github.com/hiedanoajuu)
- Twitter/X: [@hiedanoajuu](https://x.com/@hiedanoajuu)
- Blog: [ajuu.org](https://ajuu.org)
- E-mail: [hieda@ajuu.org](mailto:hieda@ajuu.org)
