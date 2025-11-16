
# **Online Shopping Billing System (Console-Based in C++)**

A fully functional **console-based shopping and billing application** built in **C++**, supporting multiple product categories, admin inventory management, and automated billing.
The system uses **file handling** for persistent storage, supports **case-insensitive search**, and provides a simple and interactive shopping experience.

---

## 🛒 **Features**

### 🔐 **Admin Panel (Password Protected)**

* Add new items to any category
* Update existing product quantities automatically
* Prevents duplicate items by checking name + price
* Stores all data persistently using `.txt` files

### 👤 **Customer Panel (Shopping System)**

* Browse through multiple product categories
* Purchase multiple different items at once
* Automatic billing based on quantity and price
* Generates a summary of all purchased items
* Updates inventory after each purchase

### 📂 **File-Based Inventory System**

Each category has its own file:

* `electronicitems.txt`
* `studymaterialitem.txt`
* `homedecoritem.txt`
* `makeupitem.txt`
* `furnituresitem.txt`

All items are stored in this format:

```
ProductName : Rs.Price : Quantity - X
```

---

## 📁 **Categories Supported**

1. Electronics
2. Study Material
3. Home Decor
4. Makeup Items
5. Furnitures

---

## 🧠 **How the System Works**

### **Admin Flow**

1. Select **Add Item**
2. Login using:

   * **ID:** admin
   * **Password:** 123
3. Select category
4. Enter number of items to add
5. Inventory is updated in real-time

### **Customer Flow**

1. Select **Shop Item**
2. Choose category
3. View available products
4. Enter how many different products you want to buy
5. Enter product name → quantity
6. System checks stock, calculates cost, and generates bill

---

## 🏗️ **Project Structure**

```
Online-Shopping-Billing-System.cpp   # Main C++ source code
electronicitems.txt                  # Inventory file (auto-generated)
studymaterialitem.txt
homedecoritem.txt
makeupitem.txt
furnituresitem.txt
```

---

## 🧩 **Key Functionalities in Code**

### ✔ Product Class

Stores name, quantity, and price

### ✔ additem Class

Handles:

* Adding products
* Updating quantities
* Displaying inventory
* Purchasing items
* Automatic total bill calculation

### ✔ Case-Insensitive Search

Uses custom `toLower()` for matching product names regardless of case.

### ✔ Persistent Storage

C++ file handling (`ifstream`, `ofstream`) ensures inventory is saved even after program closes.

### ✔ Real-Time Inventory Update

After every purchase or addition, updated stock is written back to the corresponding text file.

---

## ▶️ **How to Run**

### **Compile**

```bash
g++ Online-Shopping-Billing-System.cpp -o shopping
```

### **Run**

```bash
./shopping
```

---

## 📝 **Example Inventory Format**

```
Laptop : Rs.55000 : Quantity - 10
Keyboard : Rs.1200 : Quantity - 18
Decoration Light : Rs.450 : Quantity - 30
```

---


## 👨‍💻 **Developer**

**Sanchit Jain**
Built as part of a computer science project.

