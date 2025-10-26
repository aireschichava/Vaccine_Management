# Vaccine Management System
> **Note:** This project was developed as an academic project for the subject *Algorithms and Data Structures (IAED)* at Instituto Superior Técnico, University of Lisbon.

This project is a C-based vaccine management system designed for academic purposes. It was developed individually for the IAED course at Instituto Superior Técnico, University of Lisbon. The system allows you to manage vaccine batches, user inoculations, and simulate time advancement, following strict memory and input/output requirements.

## Features
- Register and manage vaccine batches
- Apply vaccine doses to users
- List, remove, and query vaccines and inoculations
- Simulate time advancement
- Error messages in English and Portuguese (with `pt` argument)

## Technologies
- C (GCC recommended)
- Makefile (for automated testing)

## Getting Started
1. Compile the project with:
   ```sh
   gcc -O3 -Wall -Wextra -Werror -Wno-unused-result -o proj *.c
   ```
2. (Optional) Unzip public tests:
   ```sh
   unzip public-tests.zip
   cd public-tests
   ```
3. Run all public tests with:
   ```sh
   make
   ```
   The Makefile will compile, run, and compare outputs, showing which tests passed or failed.

## Usage
- Run the program:
  ```sh
  ./proj < test.in > test.myout
  diff test.myout test.out
  ```
- For Portuguese error messages:
  ```sh
  ./proj pt < test.in > test.myout
  ```

## Project Structure
- `.c` and `.h` files — Core logic and data structures
- `public-tests/` — Public test cases and Makefile for automated testing
- `debugging.md` — Debugging tips
- `guidelines.md` — Programming guidelines

## Notes
- No global variables, `goto`, `extern`, or `qsort` were allowed.

## Testing
- Passed all public tests
- Passed all of private tests

## Author
- Aires Nélio Chichava

## License
This project is for educational purposes only.
