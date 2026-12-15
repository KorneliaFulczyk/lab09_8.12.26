// lab09_8.12.26.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdio.h>
using namespace std;

 
    struct Node { //kod 9_01
        int key = -1;
        string data = "";
        Node* next = nullptr;
        Node* prev = nullptr;
    };

    Node* head = nullptr; //globalny wskaznik zawsze pokazujacy pierszy wezel
    Node* tail = nullptr; // wskaznik na ostatni element
    Node* lastAdded;
    Node* elementToRemove;

    void insertNode(int key, string data);
    void displayList();
    void deleteElement(Node* elementToRemove);
    void wyswietlanieMenu();
   void insertAfter(Node* wskazany, int key, string data);
   void InsertBefore(Node* wskazany, int key, string data);
   void displayListKoniec();

    void insertNode(int key, string data) {
        Node* newNode = new Node();
        newNode->key = key;
        newNode->data = data;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (head == nullptr) {
            head = newNode;//jak nic nie ma, stworzy pierszy wezel
            tail = newNode;
            lastAdded = newNode;
        }


        /*Node* temp = head; //zawsze idz od poczatku
        while (temp->next != nullptr) { //az natrafisz na koniec listy
            temp = temp->next; //jesli jeszcze nie koniec, idziemy dalej po wskaznikach
        }

        temp->next = newNode; //w koncu jestesmy na koncu, wiec wstawiamy nowe element
        */
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;

            lastAdded->next = newNode;
            lastAdded = newNode;

        }
    }


    void insertAfter(Node* wskazany, int key, string data = "") {
        Node* newNode = new Node();
        newNode->key = key;
        newNode->data = data;
        newNode->prev = wskazany;
        newNode->next = wskazany->next;

        if (wskazany->next != nullptr) {
            wskazany->next->prev = newNode;
        }
        else {
            tail = newNode; // wstawianie za ostatnim elementem
        }

        wskazany->next = newNode;
    }

    void InsertBefore(Node* wskazany, int key, string data = "") {
        if (wskazany == nullptr) {
            return;
        }

        Node* newNode = new Node();
        newNode->key = key;
        newNode->data = data;
        newNode->next = wskazany;
        newNode->prev = wskazany->prev;

        if (wskazany->prev != nullptr) {
            wskazany->prev->next = newNode;
        }
        else {
            head = newNode; // wstawianie przed pierwszymelementem
        }

        wskazany->prev = newNode;

    }

    void displayList() {
        Node* temp = head;
        int index = 1;
        while (temp != nullptr) {
            cout << index << "Key: " << temp->key << ", Data: " << temp->data << endl;
            temp = temp->next;
            index++;
        }
    }

    void displayListKoniec() {
        Node* temp = tail;
        int index = 1;
        while (temp != nullptr) {
            cout << index << "Key: " << temp->key << ", Data: " << temp->data << endl;
            temp = temp->prev;
            index++;
        }

    }



    void wyswietlanieMenu() {
        while (1) {
            int numer;
            cout << "Menu:\n1. Dodaj nowy element.\n2. Usun element.\n3. Pokaz liste.\n4. Dodaj nowy element ZA wskazany element.\n5. Dodaj nowy element PRZED wskazany element.\n6. Pokaz liste OD KONCA.\n9. Wyjdz z programu.\nWybor: \n";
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

                Node* elementToRemove = head;
                int currentIndex = 1;
                while (elementToRemove != nullptr && currentIndex < n) {
                    elementToRemove = elementToRemove->next;
                    currentIndex++;
                }
                deleteElement(elementToRemove);
                cout << "Usunieto element.\n";
                break;
            }
            case 3: {
                cout << "Zawartosc:\n";
                displayList();
                break;
            }
            case 4: {
                
                int n;
                cout << "Gdzie wstawic element?" << endl;
                displayList();
                cout << endl << "Wybor: ";
                cin >> n;

               Node* wybrany = head;
                int currentIndex = 1;
                while (wybrany != nullptr && currentIndex < n) {
                    wybrany = wybrany->next;
                    currentIndex++;
                }

                int key = 1;
                string data;
                cout << "Podaj klucz (liczbe): ";
                cin >> key;
                cout << "Podaj dane: ";
                cin >> data;
                insertAfter(wybrany, key, data);
                break;
                
            }
            case 5: {
                int n;
                cout << "Gdzie wstawic element?" << endl;
                displayList();
                cout << endl << "Wybor: ";
                cin >> n;

                Node* wybrany = head;
                int currentIndex = 1;
                while (wybrany != nullptr && currentIndex < n) {
                    wybrany = wybrany->next;
                    currentIndex++;
                }

                if (wybrany == nullptr) {
                    cout << "Nieprawidlowy numer elementu.\n";
                    break;
                }

                int key = 1;
                string data;
                cout << "Podaj klucz (liczbe): ";
                cin >> key;
                cout << "Podaj dane: ";
                cin >> data;
                InsertBefore(wybrany, key, data);
                break;


            }
            case 6: {
                cout << "Zawartosc od konca: \n";
                displayListKoniec();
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
        
    void deleteElement(Node *elementToRemove) {
        //pierwszy i jedyny element
        if (head == elementToRemove && elementToRemove->next==nullptr) {
            head = nullptr;
            tail = nullptr;
            lastAdded = nullptr;

            delete elementToRemove;

       }
        

        //pierwszy element ale jest cos dalej
        else if (head == elementToRemove && elementToRemove->next != nullptr) {
            head = head->next;
            tail = tail->prev;
            delete elementToRemove;
        }
        //ostatni element
        else if (head != elementToRemove && elementToRemove->next == nullptr) {
            Node* element = head;
            while (element != nullptr && element->next != elementToRemove) {
                element = element->next;
            }
            if (element != nullptr) {
                element->next = nullptr;
                lastAdded = element;
            }
            delete elementToRemove;
        }

        else {
            Node* element = head;
            while (element != nullptr && element->next != elementToRemove) {
                element = element->next;
            }
            if (element != nullptr) {
                element->next = elementToRemove->next;
            }
            delete elementToRemove;
        }
        
        /*
        //usuwanie z poczatku listy i to jedyny element
        if (head == last) {
            head = nullptr;
            last = nullptr;
            lastAdded = nullptr;

            delete elementToRemove;
        }

        else {
            head = head->next;
            last = last->prev;
            
            delete elementToRemove;
        }
        */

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

   




