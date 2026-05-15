#include<iostream>
using namespace std;

class CountMinSketch
{
    int table[3][10];

public:

    // Constructor
    CountMinSketch()
    {
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 10; j++)
            {
                table[i][j] = 0;
            }
        }
    }

    // Hash Function 1
    int hash1(string key)
    {
        int sum = 0;

        for(int i = 0; i < key.length(); i++)
        {
            sum += key[i];
        }

        return sum % 10;
    }

    // Hash Function 2
    int hash2(string key)
    {
        int sum = 0;

        for(int i = 0; i < key.length(); i++)
        {
            sum += key[i] * (i + 1);
        }

        return sum % 10;
    }

    // Hash Function 3
    int hash3(string key)
    {
        int sum = 0;

        for(int i = 0; i < key.length(); i++)
        {
            sum += key[i] * 7;
        }

        return sum % 10;
    }

    // Insert
    void insert(string key)
    {
        int h1 = hash1(key);
        int h2 = hash2(key);
        int h3 = hash3(key);

        table[0][h1]++;
        table[1][h2]++;
        table[2][h3]++;

        cout << key << " inserted\n";
    }

    // Frequency Estimation
    void frequency(string key)
    {
        int h1 = hash1(key);
        int h2 = hash2(key);
        int h3 = hash3(key);

        int f1 = table[0][h1];
        int f2 = table[1][h2];
        int f3 = table[2][h3];

        int minFreq = f1;

        if(f2 < minFreq)
        {
            minFreq = f2;
        }

        if(f3 < minFreq)
        {
            minFreq = f3;
        }

        cout << "Estimated frequency of "
             << key << " = "
             << minFreq << endl;
    }

    // Display Table
    void display()
    {
        cout << "\nCount-Min Sketch Table:\n";

        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 10; j++)
            {
                cout << table[i][j] << " ";
            }

            cout << endl;
        }
    }
};

int main()
{
    CountMinSketch cms;

    int n, choice;
    string word;

    cout << "How many strings to insert? ";
    cin >> n;

    cout << "Enter strings:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> word;

        cms.insert(word);
    }

    do
    {
        cout << "\n1. Find Frequency";
        cout << "\n2. Display Table";
        cout << "\n3. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:

                cout << "Enter string: ";
                cin >> word;

                cms.frequency(word);

                break;

            case 2:

                cms.display();

                break;

            case 3:

                cout << "Program Ended\n";

                break;

            default:

                cout << "Invalid Choice\n";
        }

    } while(choice != 3);

    return 0;
}