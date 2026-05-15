#include<iostream>
using namespace std;

class BloomFilter
{
	public:
    int bitArray[20];
    // Hash Function 1
    int hash1(string key)
    {
        int sum = 0;

        for(int i = 0; i < key.length(); i++)
        {
            sum += key[i];
        }

        return sum % 20;
    }

    // Hash Function 2
    int hash2(string key)
    {
        int sum = 0;

        for(int i = 0; i < key.length(); i++)
        {
            sum += (key[i] * (i + 1));
        }

        return sum % 20;
    }

    // Insert
    void insert(string key)
    {
        int index1 = hash1(key);
        int index2 = hash2(key);

        bitArray[index1] = 1;
        bitArray[index2] = 1;
    }

    // Search
    void search(string key)
    {
        int index1 = hash1(key);
        int index2 = hash2(key);

        if(bitArray[index1] == 1 &&
           bitArray[index2] == 1)
        {
            cout << key
                 << " MAY be present\n";
        }
        else
        {
            cout << key
                 << " is DEFINITELY NOT present\n";
        }
    }

    // Display
    void display()
    {
        cout << "\nBit Array:\n";

        for(int i = 0; i < 20; i++)
        {
            cout << bitArray[i] << " ";
        }

        cout << endl;
    }
};

int main()
{
    BloomFilter bf;

    bf.insert("apple");
    bf.insert("banana");
    bf.insert("mango");

    bf.display();

    bf.search("apple");

    bf.search("grapes");

    return 0;
}