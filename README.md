# Personal Finance Tracker

A personal finance management application built using C that helps users track their income, expenses, and monthly budgets through a browser-based dashboard.

## Features

- **Add Transactions:** Record income and expenses with descriptions and categories.
- **View Transactions:** Display transaction history with dates and amounts.
- **Delete Transactions:** Remove unwanted transactions.
- **Search Transactions:** Search transactions using descriptions or categories.
- **Financial Summary:** View total income, total expenses, and remaining balance.
- **Monthly Budget:** Set and manage a monthly spending budget.
- **Budget Alerts:** Receive alerts based on budget utilisation.
- **Expense Analytics:** View expenses grouped by category.
- **Browser Dashboard:** Manage finances through a web-based interface.
- **Data Storage:** Store transaction and budget information in local text files.

## Technologies Used

- C – Backend logic and financial calculations.
- HTML – Webpage structure and forms.
- CSS – Dashboard styling.
- Mongoose – Embedded web server library.
- GCC – C compiler.
- Git and GitHub – Version control.

## Project Structure


Personal-Finance-Tracker/
│
├── src/
│   ├── main.c
│   ├── server.c
│   ├── mongoose.c
│   └── mongoose.h
│
├── web/
│   └── index.html
│
├── data/
│   ├── transactions.txt
│   └── budget.txt
│
├── docs/
├── .gitignore
└── README.md


## How to Run

### 1. Clone the repository
git clone https://github.com/mitraaadrita2007-jpg/Personal-Finance-Tracker.git


### 2. Navigate to the project directory
cd Personal-Finance-Tracker


### 3. Compile the web server
gcc -D_POSIX_C_SOURCE=200000L src/server.c src/mongoose.c -o finance_server.exe -lws2_32


### 4. Start the server
.\finance_server.exe


### 5. Open the application
Open the following address in your browser:
http://127.0.0.1:8000


## Learning Outcomes

- Understanding structures, arrays, functions, and pointers in C.
- File handling and persistent data storage.
- Building a browser-based interface connected to a C backend.
- Handling HTTP requests using Mongoose.
- Using Git and GitHub for project management.

## Author

**Personal Finance Tracker** – A C programming project developed to practise programming concepts and backend development.