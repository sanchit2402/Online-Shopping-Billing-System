#include <iostream>
#include <cstring>
#include <fstream>
#include <windows.h>
#include <vector>
#include <algorithm> // For std::transform
using namespace std;

void intro();
struct Product
{
    string name;
    int quantityy;
    int price;

    // Constructor for convenience
    Product(string n, int q, int p) : name(n), quantityy(q), price(p) {}
};

class additem
{
    int quantity, rate;
    string item;

public:
    void setItems(int d, int e)
    {
        string a;
        int b, c;
        vector<Product> inventory;

        // Open the respective file for reading existing inventory
        ifstream inFile;
        switch (e)
        {
        case 1:
            inFile.open("electronicitems.txt");
            break;
        case 2:
            inFile.open("studymaterialitem.txt");
            break;
        case 3:
            inFile.open("homedecoritem.txt");
            break;
        case 4:
            inFile.open("makeupitem.txt");
            break;
        case 5:
            inFile.open("furnituresitem.txt");
            break;
        default:
            cout << "Invalid category selected." << endl;
            return;
        }

        // Read existing inventory into vector
        string line;
        while (getline(inFile, line))
        {
            size_t pos1 = line.find(" : Rs.");
            size_t pos2 = line.find(" : Quantity - ");
            if (pos1 != string::npos && pos2 != string::npos)
            {
                string name = line.substr(0, pos1);
                int price = stoi(line.substr(pos1 + 6, pos2 - (pos1 + 6)));
                int quantity = stoi(line.substr(pos2 + 13));
                inventory.emplace_back(name, quantity, price);
            }
        }
        inFile.close();

        // Adding new items or updating existing ones
        for (int i = 0; i < d; i++)
        {
            cout << "Enter The Name Of The Product: ";
            cin.ignore();
            getline(cin, a);
            cout << "Enter The Rate Of The Product: ";
            cin >> b;
            cout << "Enter The Quantity Of The Product: ";
            cin >> c;

            // Check if the product already exists
            bool found = false;
            for (auto &item : inventory)
            {
                if (toLower(item.name) == toLower(a) && item.price == b)
                {
                    item.quantityy += c; // Update quantity
                    found = true;
                    break;
                }
            }

            // If not found, add a new product
            if (!found)
            {
                inventory.emplace_back(a, c, b);
            }

            cout << endl
                 << "Product added/updated successfully!" << endl
                 << endl;
        }

        // Save updated inventory back to file
        ofstream outFile;
        switch (e)
        {
        case 1:
            outFile.open("electronicitems.txt");
            break;
        case 2:
            outFile.open("studymaterialitem.txt");
            break;
        case 3:
            outFile.open("homedecoritem.txt");
            break;
        case 4:
            outFile.open("makeupitem.txt");
            break;
        case 5:
            outFile.open("furnituresitem.txt");
            break;
        }
        for (const auto &item : inventory)
        {
            outFile << item.name << " : Rs." << item.price
                    << " : Quantity - " << item.quantityy << endl;
        }
        outFile.close();

        cout << endl
             << "Inventory updated successfully." << endl;
        Sleep(2000);
        intro();

        item = a;
        rate = b;
        quantity = c;
    }

    void display(int e)
    {
        ifstream iot;

        switch (e)
        {
        case 1:
            iot.open("electronicitems.txt");
            break;
        case 2:
            iot.open("studymaterialitem.txt");
            break;
        case 3:
            iot.open("homedecoritem.txt");
            break;
        case 4:
            iot.open("makeupitem.txt");
            break;
        case 5:
            iot.open("furnituresitem.txt");
            break;

        default:
            cout << "Invalid selection." << endl;
            break;
        }
        while (getline(iot, item))
        {
            cout << item << endl;
        }
    }

    string toLower(const string &str)
    {
        string lowerStr = str;
        transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
        return lowerStr;
    }

void purchase(int category)
{
    string itemname;
    int quant;
    vector<Product> inventory;

    // Open the respective category file for reading
    ifstream iot;
    switch (category)
    {
    case 1: iot.open("electronicitems.txt"); break;
    case 2: iot.open("studymaterialitem.txt"); break;
    case 3: iot.open("homedecoritem.txt"); break;
    case 4: iot.open("makeupitem.txt"); break;
    case 5: iot.open("furnituresitem.txt"); break;
    default:
        cout << "Invalid selection." << endl;
        return;
    }

    // Read inventory from the file
    string line;
    while (getline(iot, line))
    {
        size_t pos1 = line.find(" : Rs.");
        size_t pos2 = line.find(" : Quantity - ");
        if (pos1 != string::npos && pos2 != string::npos)
        {
            string name = line.substr(0, pos1);
            int price = stoi(line.substr(pos1 + 6, pos2 - (pos1 + 6)));
            int quantity = stoi(line.substr(pos2 + 13));
            inventory.emplace_back(name, quantity, price);
        }
    }
    iot.close();

    // Display available items
    cout << "Available Items:\n";
    for (const auto &item : inventory)
    {
        cout << "Product: " << item.name << ", Price: Rs." << item.price
             << ", Quantity: " << item.quantityy << endl;
    }

    // Ask user for the number of products to purchase
    int numProducts;
    cout << "\nHow many different products do you want to purchase? ";
    cin >> numProducts;
    cin.ignore(); // clear newline before getline

    vector<Product> selectedItems;
    int totalBill = 0;

    for (int i = 0; i < numProducts; i++)
    {
        cout << "\nEnter the name of the product to purchase: ";
        getline(cin, itemname);

        bool found = false;
        for (auto &item : inventory)
        {
            if (toLower(item.name) == toLower(itemname))
            {
                found = true;

                cout << "Enter the quantity: ";
                cin >> quant;
                cin.ignore(); // Clear input buffer for next getline

                if (item.quantityy >= quant)
                {
                    item.quantityy -= quant;
                    int cost = quant * item.price;
                    totalBill += cost;
                    selectedItems.emplace_back(item.name, quant, item.price);
                    cout << "Added " << quant << " x " << item.name << " to your cart. Total cost: Rs." << cost << endl;
                }
                else
                {
                    cout << "Insufficient stock for " << item.name << ". Available: " << item.quantityy << endl;
                }
                break;
            }
        }

        if (!found)
        {
            cout << "Item not found: " << itemname << endl;
        }
    }

    // If nothing was selected
    if (selectedItems.empty())
    {
        cout << "\nNo valid items purchased. " << endl;
        Sleep(2000);
        return;
    }

    // Display selected items and total bill
    system("cls");
    cout << "You have purchased the following items:\n";
    for (const auto &item : selectedItems)
    {
        cout << "Product: " << item.name << ", Quantity: " << item.quantityy
             << ", Price per unit: Rs." << item.price
             << ", Total: Rs." << (item.quantityy * item.price) << endl;
    }

    cout << "\nTotal Bill = Rs." << totalBill << endl;

    // Save updated inventory back to file
    ofstream outFile;
    switch (category)
    {
    case 1: outFile.open("electronicitems.txt"); break;
    case 2: outFile.open("studymaterialitem.txt"); break;
    case 3: outFile.open("homedecoritem.txt"); break;
    case 4: outFile.open("makeupitem.txt"); break;
    case 5: outFile.open("furnituresitem.txt"); break;
    }

    for (const auto &item : inventory)
    {
        outFile << item.name << " : Rs." << item.price
                << " : Quantity - " << item.quantityy << endl;
    }
    outFile.close();
}
};


void Category()
{
    int a;
    bool exit = false;
    while (!exit)
    {
        system("cls");

        cout << "\tCategories Of the Product : " << endl;
        cout << "\t1. Electronics" << endl;
        cout << "\t2. Study Material" << endl;
        cout << "\t3. Home Decor" << endl;
        cout << "\t4. Makeup Items" << endl;
        cout << "\t5. Furnitures" << endl
             << endl;
        exit = true;
    }
}

void ask(int a)
{

    if (a == 1 || a == 2 || a == 3 || a == 4 || a == 5)
    {

        bool exit = false;
        additem b;
        while (!exit)
        {

            system("cls");
            int size;
            cout << "How many product you want to add : ";
            cin >> size;
            system("cls");
            b.setItems(size, a);

            exit = true;
        }
    }
    else
    {
        cout << endl
             << "\tInvalid Selection. " << endl;
        Sleep(2000);
        intro();
    }
}

void intro()
{
    int a, d;
    string b, c;

    bool exit = false;
    while (!exit)
    {
        system("cls");

        cout << "\nWelcome To The Online Shopping Billing System " << endl;
        cout << "*********************************************" << endl;
        cout << "                       Made By - Sanchit Jain" << endl;

        cout << endl
             << "\t1. Add Item  (Admin Only)" << endl;
        cout << "\t2. Shop Item" << endl;

        cout << endl
             << "\tEnter The Choice (1/2) : ";
        cin >> a;
        system("cls");
        if (a == 1)
        {
            cout << endl
                 << "Login For Add Item :-" << endl;
            cout << "******************" << endl;
            cout << endl
                 << "Enter ID : ";
            cin >> b;
            cout << endl
                 << "Enter Password : ";
            cin >> c;
            if (b == "admin" && c == "123")
            {
                cout << endl
                     << "Login Successfull.";
                Sleep(2000);
                Category();
                cout << "Enter The Choice (1/2/3/4/5) : ";
                cin >> d;
                ask(d);
            }
            else
            {
                cout << endl
                     << "Invaild Id or Password.";
                Sleep(2000);
                intro();
            }
        }

        else if (a == 2)
        {
            Category();
            additem b;
            cout << "Enter The Choice (1/2/3/4/5) : ";
            cin >> d;
            system("cls");
            b.purchase(d);
        }

        exit = true;
    }
}

int main()
{

    intro();

    return 0;
}