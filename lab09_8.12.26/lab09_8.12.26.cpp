// lab09_8.12.26.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdio.h>
        using namespace std;

    void insertNode(int key, string data);
    void displayList();
    void deleteElement();
    void wyswietlanieMenu();

    

    struct Node { //kod 9_01
        int key = -1;
        string data = "";
        Node* next = nullptr;
    };

    Node* head = nullptr; //globalny wskaznik zawsze pokazujacy pierszy wezel
    Node* lastAdded;
    Node* element;
    Node* elementToRemove;

    void insertNode(int key, string data) {
        Node* newNode = new Node();
        newNode->key = key;
        newNode->data = data;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;//jak nic nie ma, stworzy pierszy wezel
            lastAdded = newNode;
        }

        /*Node* temp = head; //zawsze idz od poczatku
        while (temp->next != nullptr) { //az natrafisz na koniec listy
            temp = temp->next; //jesli jeszcze nie koniec, idziemy dalej po wskaznikach
        }

        temp->next = newNode; //w koncu jestesmy na koncu, wiec wstawiamy nowe element
        */
        else {
            lastAdded->next = newNode;
            lastAdded = newNode;

        }
    }

    void displayList() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << "Key: " << temp->key << ", Data: " << temp->data << endl;
            temp = temp->next;
        }
    }



    void wyswietlanieMenu() {
        while (1) {
            int numer;
            cout << "Menu:\n1. Dodaj nowy element.\n2. Usun element.\n3. Pokaz liste.\n9. Wyjdz z programu.\nWybor: \n";
            cin >> numer;

            switch (numer) {
            case 1: {
                int key = 1;
                string data;
                cout << "Podaj klucz (liczbe): ";
                cin >> key;
                cout << "Podaj dane: ";
                cin >> data;
                insertNode(key, data);
                break;
            }
            case 2: {
                int n;
                cout << "Ktory element usunac?\n";
                displayList();
                cout << "Wybor:";
                cin >> n;
                break;
            }
            case 3: {
                cout << "Zawartosc:\n";
                displayList();
                break;
            }
            case 9: {
                cout << "Wychodze.\n";
                return;

            }
            default: {
                cout << "Nieznany! Wpisz poprawna wartosc.\n";
                break;
            }

            }
        }
    }
        
    void deleteElement() {
        
        if (head == elementToRemove && elementToRemove->next==nullptr) {
            head = nullptr;
            lastAdded = nullptr;

            delete elementToRemove;
       }
        
        if (head == elementToRemove && elementToRemove->next != nullptr) {
            head = head->next;
            delete elementToRemove;
        }
        


    }

    int main() {
        //zadanie 1
        /*
        int n, key;
        string data;
        cout << "Enter the number of nodes: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "Enter key and data for node " << i + 1 << ": " << endl;
            cout << "Please write integer number: ";
            cin >> key;
            cout << "Please write any string: ";
            cin >> data;
            insertNode(key, data);
        }

        cout << "The entire list:" << endl;
        displayList();
        */

        //zadanie 2
        wyswietlanieMenu();

    }

   




