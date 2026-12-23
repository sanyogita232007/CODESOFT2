 Tic-Tac-Toe AI in C++

Artificial Intelligence Internship - codesoftTask 2
By <Sanyogita Shukla>

## About this project

For Task 2 of my AI internship, I built a Tic-Tac-Toe game in C++ where you play against a computer player. I used the Minimax algorithm with Alpha-Beta Pruning, so on the hardest level the AI never loses. The best a human can do is a draw.
I chose C++ because I wanted to practice it, and because it runs the search very fast.

## What I used

- **Minimax:** the AI looks at every possible way the game can go and picks the move that gives the best result.
- **Alpha-Beta Pruning:** an improvement on Minimax. It skips moves that can't change the final answer, so the AI does much less work.

## How to run it

 Make sure g++ is installed (I used g++ 15.2.0 from MSYS2 on Windows).
 Open a terminal in the project folder and compile: g++ -std=c++17 -O2 main.cpp -o game
 Run the game: .\game.exe        
 Choose a difficulty: 1 = easy, 2 = medium, 3 = hard.
 You play as **X** and the AI plays as **O**. Type a number from 1 to 9 to place your move. The cells are numbered like this:

 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9

To run the speed test (Minimax vs Alpha-Beta): .\game.exe --bench


## How the AI makes a decision

Before the AI plays, it imagines the rest of the game for every possible move, and gives each ending a score:

- AI wins: high score
- Human wins: low score
- Draw: 0

On its own turn, the AI picks the highest score. On my turn, it assumes I will pick the lowest score, because that is best for me. That is where the name Minimax comes from.

I also subtract the depth from the score. This makes the AI prefer a quick win over a slow win, and a slow loss over a quick loss.

## Difficulty levels

 What the AI does 

| 1 - Easy | Plays a random move |
| 2 - Medium | Half the time random, half the time the best move |
| 3 - Hard | Always plays the best move |

## My results

I ran the benchmark to see how much Alpha-Beta Pruning helps. This is how many positions the AI searched to choose one move:

| Position | Minimax | Alpha-Beta | Less work |

| Empty board | 549,945 | 34,202 | 93.8% |
| After X in a corner | 59,704 | 6,304 | 89.4% |
| After X in the center | 55,504 | 8,465 | 84.7% |

And this is the time taken on my laptop (in milliseconds):

| Position | Minimax | Alpha-Beta |

| Empty board | 59.167 | 4.732 |
| After X in a corner | 5.822 | 0.835 |
| After X in the center | 5.111 | 1.032 |

Alpha-Beta Pruning picks the same move as plain Minimax, but with far fewer positions searched. On the empty board, it was about 12 times faster.

## What I learned

- How a game tree works, and how Minimax picks the best move
- How Alpha-Beta Pruning cuts out useless work
- Using recursion, and undoing a move after trying it (backtracking)
- How to measure and compare the speed of two algorithms

## Ideas for the future

- Add a graphical interface
- Let the player choose X or O
- Try a bigger board, like 4x4