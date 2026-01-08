# Customer Support Chatbot in C

## 📌 Project Overview
This project is a **file-based customer support chatbot** developed using **C programming**.
It operates from **two perspectives**:
- Customer
- Admin

The chatbot responds to user queries using predefined keywords and supports **error tolerance** in user input.

---

## ⚙️ Features
- Keyword-based automated responses
- Handles **up to 2 typing errors** in keywords
- Chat history stored with **timestamps**
- File handling for persistent data storage
- Secure admin login with password authentication
- Admin can:
  - View and clear chat history
  - Add, delete, and list keywords
  - View unrecognized user inputs

---

## 🛠️ Technologies Used
- C Programming
- File Handling
- String Manipulation
- Dynamic Memory Allocation
- Basic Authentication Logic

---

## 📂 Files Used
- `chatbot.c` – Main source code
- `keywords.txt` – Stores keywords, responses, and actions
- `chat_history.txt` – Stores chat logs (runtime-generated)
- `unrec.txt` – Stores unrecognized queries

---

## How to Run
1. Compile the program using a C compiler:
   gcc chatbot.c -o chatbot
2. Run the executable:
   ./chatbot

---

## Acknowledgement
This project was developed under the guidance of Prof. Pankaj Badoni.

---

## Author
Radhika Mehrotra  
B.Tech CSE Student

---


