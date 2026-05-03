#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

struct Resident
{
    string id;
    string name;
    double weight;
    int points;
};

struct HashNode
{
    Resident data;
    HashNode *next;
    HashNode(Resident r) : data(r), next(nullptr) {}
};

class WasteWiseStorage
{
private:
    static const int TABLE_SIZE = 15;
    HashNode *table[TABLE_SIZE];

    int hashFunction(string id)
    {
        int hash = 0;
        for (char c : id)
            hash += c;
        return hash % TABLE_SIZE;
    }

public:
    WasteWiseStorage()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = nullptr;
    }

    void saveToFile()
    {
        ofstream outFile("waste_data.txt");
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            HashNode *curr = table[i];
            while (curr)
            {
                outFile << curr->data.id << ","
                        << curr->data.name << ","
                        << curr->data.weight << ","
                        << curr->data.points << endl;
                curr = curr->next;
            }
        }
        outFile.close();
    }

    void loadFromFile()
    {
        ifstream inFile("waste_data.txt");
        if (!inFile)
            return;

        string line;
        while (getline(inFile, line))
        {
            stringstream ss(line);
            string id, name, weightStr, pointsStr;

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, weightStr, ',');
            getline(ss, pointsStr, ',');

            if (!id.empty())
            {
                Resident r = {id, name, stod(weightStr), stoi(pointsStr)};
                int index = hashFunction(id);
                HashNode *newNode = new HashNode(r);
                newNode->next = table[index];
                table[index] = newNode;
            }
        }
        inFile.close();
    }

    void addOrUpdate(string id, string name, double weight)
    {
        int index = hashFunction(id);
        HashNode *entry = table[index];

        while (entry != nullptr)
        {
            if (entry->data.id == id)
            {
                entry->data.weight += weight;
                entry->data.points += (int)(weight * 10);
                saveToFile();
                cout << "\n>>> Updated existing resident.\n";
                return;
            }
            entry = entry->next;
        }

        Resident newRes = {id, name, weight, (int)(weight * 10)};
        HashNode *newNode = new HashNode(newRes);
        newNode->next = table[index];
        table[index] = newNode;
        saveToFile();
        cout << "\n>>> New resident registered.\n";
    }

    Resident *find(string id)
    {
        int index = hashFunction(id);
        HashNode *entry = table[index];
        while (entry != nullptr)
        {
            if (entry->data.id == id)
                return &(entry->data);
            entry = entry->next;
        }
        return nullptr;
    }

    void collectWeights(vector<double> &weights)
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            HashNode *curr = table[i];
            while (curr)
            {
                weights.push_back(curr->data.weight);
                curr = curr->next;
            }
        }
    }

    void displayReport()
    {
        cout << "\n"
             << left << setw(10) << "ID" << " | " << setw(15) << "Name"
             << " | " << setw(8) << "Weight" << " | " << "Points" << endl;
        cout << string(45, '-') << endl;
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            HashNode *curr = table[i];
            while (curr)
            {
                cout << left << setw(10) << curr->data.id << " | " << setw(15) << curr->data.name
                     << " | " << setw(8) << curr->data.weight << " | " << curr->data.points << endl;
                curr = curr->next;
            }
        }
    }
};

double calculateTotal(const vector<double> &w, int n)
{
    if (n <= 0)
        return 0;
    return w[n - 1] + calculateTotal(w, n - 1);
}

int main()
{
    WasteWiseStorage storage;
    storage.loadFromFile();
    int choice;

    while (true)
    {
        cout << "\n[ WASTEWISE FILE SYSTEM ]\n";
        cout << "1. Add/Update Collection\n";
        cout << "2. Search\n";
        cout << "3. Impact Report\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string id, name;
            double w;
            cout << "ID: ";
            cin >> id;
            Resident *r = storage.find(id);
            if (!r)
            {
                cout << "Name: ";
                cin.ignore();
                getline(cin, name);
            }
            else
            {
                name = r->name;
            }
            cout << "Weight (kg): ";
            cin >> w;
            storage.addOrUpdate(id, name, w);
        }
        else if (choice == 2)
        {
            string id;
            cout << "Search ID: ";
            cin >> id;
            Resident *r = storage.find(id);
            if (r)
                cout << "Found: " << r->name << " - " << r->weight << "kg\n";
            else
                cout << "Not found.\n";
        }
        else if (choice == 3)
        {
            storage.displayReport();
            vector<double> weights;
            storage.collectWeights(weights);
            if (!weights.empty())
                cout << "\nTOTAL COMMUNITY PLASTIC: " << calculateTotal(weights, weights.size()) << " kg\n";
        }
        else if (choice == 4)
        {
            break;
        }
    }
    return 0;
}
