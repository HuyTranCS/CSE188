# NLP Semantic FAQ Chatbot

## 📖 Overview
This project is a hybrid C++/Python Question Answering (QA) retrieval system. It replaces traditional, rigid keyword-matching algorithms (like TF-IDF) with a dense vector semantic search. 

* **The Python Backend:** Uses PyTorch and the `sentence-transformers` library (`all-MiniLM-L6-v2`) to translate raw text into 384-dimensional dense math vectors.
* **The C++ Frontend:** Acts as a high-speed retrieval engine, calculating Cosine Similarity to find the closest matching FAQ in the database.
* **The Bridge:** C++ and Python communicate seamlessly through Inter-Process Communication (IPC) using OS-level pipes.

---

## ⚠️ Important Prerequisites
Before you can run this project, you **must** have the following installed on your machine:

1. **A C++17 Compiler:** (e.g., `g++` via MinGW/MSYS2 for Windows, or standard `g++` on Linux).
2. **Python:** You must have Python installed and added to your system's PATH.
   * *CRITICAL WARNING:* This project is configured for environments where the Python command is simply **`python`**, *not* `python3` (typical for standard Windows setups). Ensure your terminal recognizes the `python` command before proceeding.
3. **Sentence Transformers Library:** The deep learning model requires this specific Python package to run.

---

## ⚙️ Setup & Installation

**1. Install the required Python library:**
Open your terminal in the project directory and run:
```bash
pip install sentence-transformers==3.0.0
**2. Verify your data files:**
Ensure that your raw text files (e.g., healthcare.txt, tech.txt) are present in the directory. The Python script will automatically read any .txt files and convert them into _embeddings.txt files.



