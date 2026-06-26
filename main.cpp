/**
* @file main.cpp
* @brief Hlavní soubor projektu
*/
#include <iostream>
#include <string>
#include <vector>
#include <fstream> // vysledny txt soubor
#include "dag.h"
using namespace std;

/**
* @brief hlavní funkce která to celé řídí.
* řeší argumenty z příkazového řádku, volá načtení a kontrolu grafu. Vypisuje výsledky a ukládá kompletní DAG do textového souboru.
* @param argc počet argumentů
* @param argv pole s argumenty
*/
int main(int argc, char *argv[]) {
    int vertex = 0;
    int edges = 0;
    vector<bool> verticesList;
    vector<int> sortedOrder;

    if (argc != 2)
    {
        cout << "Špatně zadané argumenty" << endl;
        return 0;
    }

    string fileName = argv[1];

    vector<vector<int>> graph = loadFile(fileName ,edges, vertex, verticesList);

    bool isDag = Dag(graph, vertex, verticesList, sortedOrder);

    if (isDag == true)
    {
        int maxDagEdges = (vertex * (vertex - 1)) / 2;

        int myDagEdges = 0;
        for (int i = 0; i < sortedOrder.size(); i++)
        {
            for (int j = i + 1; j < sortedOrder.size(); j++)
            {
                myDagEdges++;
            }
        }

        cout << "Zadaný graf je DAG." << endl;
        cout << "Počet vrcholů je: " << vertex << " a počet hran je: " << edges << endl;
        cout << "Očekávaný počet hran komletního DAG podle vzorce je: " << maxDagEdges << endl;
        cout << "Počet vrcholů kompletního DAG je: " << vertex << " a počet hran kompletního DAG je: " << myDagEdges << endl;

        //txt soubor
        ofstream outFile("vysledny_dag.txt");
        if (outFile.is_open())  //kontrola zda se soubor otevrel
        {
            for (int i = 0; i < sortedOrder.size(); i++)
            {
                for (int j = i + 1; j < sortedOrder.size(); j++)
                {
                    outFile << sortedOrder[i] << " " << sortedOrder[j] << "\n";
                }
            }
            outFile.close();    //zavreni souboru
        }
    }

    if (isDag == false)
    {
        cout << "Zadaný graf není DAG." << endl;
        cout << "Počet vrcholů je " << vertex << " a počet hran je " << edges << "." << endl;
    }

    return 0;
}