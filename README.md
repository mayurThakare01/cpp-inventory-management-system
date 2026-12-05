# C++ Inventory Management System

A console-based Inventory Management System built in C++, designed as a
beginner/intermediate portfolio project. It demonstrates core C++ and
Object-Oriented Programming concepts through a practical, working
application: adding, searching, updating, deleting, sorting, and billing
products, with data saved permanently to disk.

## Features

- **Add Product** — add a product with a unique ID, name, category, price, and quantity.
- **Display Products** — view all products in a clean tabular format.
- **Search Product** — search by Product ID, Name, or Category.
- **Update Product** — update name, category, price, or quantity of an existing product.
- **Delete Product** — delete a product by ID, with a confirmation prompt.
- **Sort Products** — sort by ID, Name, Price, or Quantity, ascending or descending.
- **Stock Management** — increase or decrease stock, with checks to prevent negative stock.
- **Generate Bill** — build a simple bill by selecting products and quantities, with
  subtotal, tax, and final total calculated automatically; inventory is updated
  after the sale, and every bill is appended to `bills/bills.txt`.
- **Low Stock Report** — list all products below a threshold you choose.
- **File Handling** — inventory data is loaded on startup and saved on exit
  (and on demand) to `data/products.csv`, using a simple CSV format.
- **Exception Handling** — invalid input, duplicate IDs, missing products,
  negative values, and insufficient stock are all handled gracefully with
  clear error messages instead of crashing.

## Technologies Used

- C++17
- Standard Template Library (STL): `std::vector`, `std::map`, `std::sort`
- Standard file streams (`<fstream>`) for persistence
- No external libraries or frameworks

## C++ Concepts Demonstrated

| Concept | Where it's used |
|---|---|
| Classes & Objects | `Product` and `Inventory` classes |
| Encapsulation | Private data members with public getter/setter methods |
| Constructors | Default and parameterized constructors in `Product` |
| Functions & Modular Programming | Logic split into small, focused functions across files |
| STL `vector` | Storing the list of products in `Inventory` |
| STL `map` | Tracking which Product IDs are in use for fast duplicate checks |
| Searching | Linear search by ID, substring search by name/category |
| Sorting | `std::sort` with lambda comparators for 4 fields, both orders |
| CRUD Operations | Add, Read (display/search), Update, Delete on products |
| File Handling | Loading/saving inventory as CSV; appending bills to a text file |
| Exception Handling | Custom validation using `throw`/`catch` with `std::invalid_argument` and `std::runtime_error` |
| Input Validation | Re-prompting loop for numeric and non-empty text input |

## Project Structure

```
cpp-inventory-management-system/
│
├── src/
│   ├── main.cpp        # Menu-driven interface and input validation
│   ├── Product.h        # Product class declaration
│   ├── Product.cpp       # Product class implementation
│   ├── Inventory.h       # Inventory class declaration
│   └── Inventory.cpp      # Inventory class implementation (business logic)
│
├── data/
│   └── products.csv     # Sample inventory data (loaded on startup)
│
├── bills/
│   └── .gitkeep        # Generated bills are appended to bills.txt here
│
├── README.md
├── .gitignore
└── LICENSE
```

## How to Compile

**Windows:**
```
g++ -std=c++17 src/*.cpp -o inventory
inventory
```

**Linux / macOS:**
```
g++ -std=c++17 src/*.cpp -o inventory
./inventory
```

> Run the compiled program from the project's root folder (the folder that
> contains `data/` and `bills/`), so it can find `data/products.csv` and
> save bills correctly.

## How to Run

After compiling, simply run the executable and use the on-screen menu:

```
========================================
        INVENTORY MANAGEMENT SYSTEM
========================================
1.  Add Product
2.  Display Products
3.  Search Product
4.  Update Product
5.  Delete Product
6.  Sort Products
7.  Increase Stock
8.  Decrease Stock
9.  Generate Bill
10. Low Stock Report
11. Save Data
12. Exit
----------------------------------------
Enter your choice:
```

## Example Usage

```
Enter your choice: 1
Enter Product ID: 106
Enter Product Name: Desk Lamp
Enter Category: Furniture
Enter Price: 799
Enter Quantity: 15
Product added successfully.

Enter your choice: 2
ID    Name                Category       Price     Quantity
-------------------------------------------------------------
101   Laptop              Electronics    55000.00  10
102   Wireless Mouse      Electronics    450.00    60
106   Desk Lamp           Furniture      799.00    15
```

## Screenshots

> Add screenshots of the running application here before uploading to GitHub.

- ![Main Menu](screenshots/main-menu.png)
- ![Display Products](screenshots/display-products.png)
- ![Generate Bill](screenshots/generate-bill.png)

## Future Improvements

- Support CSV fields that contain commas (proper CSV escaping/quoting).
- Add a graphical or web-based front end.
- Add multi-user login and role-based access.
- Add unit tests for the `Product` and `Inventory` classes.
- Store data in a lightweight database (e.g., SQLite) instead of a flat file.

## Author

Shreyashi Raghuwanshi
B.Tech Information Technology, Yeshwantrao Chavan College of Engineering, Nagpur
