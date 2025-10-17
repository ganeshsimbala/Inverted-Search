# Inverted Search Engine - C Project

## 📌 Project Description

This project implements a **text-based inverted search engine** using C. It indexes words from multiple `.txt` files and allows users to search which files contain a specific word, mimicking the behavior of a search engine on a small scale.

---

## ✅ Features

- 📝 Validates and loads multiple `.txt` files
- 📦 Creates a word-to-file inverted index
- 🔎 Allows word search 
- 💾 Saves and reloads database from a `.txt` file
- 🧠 Uses hash table with chaining for fast lookup
- 🧼 Frees memory properly on exit

---

## 🧱 Data Structures Used

- `hash_t[27]` – Hash table (A-Z,a-z + others)
- `Main_node` – Unique word node
- `sub_node` – Tracks filename and word frequency
- `list` – Stores initial file list

---

## ⚙️ Functional Modules

| File               | Description                                  |
|--------------------|----------------------------------------------|
| `main.c`           | User menu and program flow                  |
| `functions.c`      | File validation, node creation              |
| `create_database.c`| Indexing words and building inverted index  |
| `search.c`         | Searching words in the database             |
| `display_database.c`| Displaying index in a tabular format       |
| `save_database.c`  | Serializing hash table to a file            |
| `update.c`         | Loading database from saved file            |
| `Exit.c`           | Memory cleanup before program exit          |
| `file.h`           | Struct definitions and function prototypes  |

---

## 🧪 How It Works

1. **Validate Input Files**: Ensure valid `.txt` files
2. **Create Database**: Read each file and tokenize words
3. **Hashing**: Use first character of word to hash into table
4. **Store**:
   - Word as key
   - Sublist of filenames and frequencies as value
5. **Search**: Quickly retrieve all files for a given word
6. **Save**: Dump hash table structure into a `.txt` file
7. **Update**: Load from previously saved `.txt` database

---

## 🧼 Exit Cleanup

Before exiting, the program frees:
- All `sub_node` linked lists
- All `Main_node` entries
- Resets hash table to NULL pointers


---

## 📝 Author

- Ganesh Simbala
- Language: C
- Project Type: File Handling + Hashing + Dynamic Structures