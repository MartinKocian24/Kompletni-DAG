/**
* @file dag.cpp
* @brief Implementace funkcí z dag.h
*/
#include <iostream>
#include <vector>
#include <queue>
#include <fstream> 
#include "dag.h"

using namespace std;

/**
* @brief načte graf z .txt souboru
* @param fileName název souboru který se má načíst
* @param originalEdgeCount tady se ukládá původní počet hran
* @param vertexCoount tady se ukládá celkový počet vrcholů
* @param verticesList vektor ve kterém se značí jaké vrcholy existují
* @return Vrací graf jako vektor vektorů (seznam sousedů)
*/
vector<vector<int>> loadFile(const string &fileName, int &originalEdgeCount, int &vertexCount, vector<bool> &verticesList)
{
    int i;
    int j;
    vertexCount = 0;
    originalEdgeCount = 0;  //pocet hran
    verticesList.clear();   //seznam vrcholu

    vector<vector<int>> graph;

    ifstream inputFile(fileName);

    if (inputFile.is_open() == false)
    {
        cout << "Nepodařilo se otevřít soubor." << endl;
        return graph;
    }

    while (inputFile >> i >> j)
    {
        originalEdgeCount++;

        if (verticesList.size() <= i)
        {
            verticesList.resize(i + 1, false);
            graph.resize(i + 1);
        }

        if (verticesList.size() <= j)
        {
            verticesList.resize(j + 1, false);
            graph.resize(j + 1);
        }

        verticesList[i] = true;
        verticesList[j] = true;

        graph[i].push_back(j);
    }

    inputFile.close();

    for (int k = 0; k < verticesList.size(); k++)
    {
        if (verticesList[k] == true)
        {
            vertexCount++;
        }
    }
    return graph;
}

/**
* @brief kontroluje jestli je graf DAG
* @note jako základ jsem použil Kahnův algoritmus. Tento algoritmus jsem převzal z webové stránky techiedelight.com
* @param graph načtený graf, který se má kontrolovat
* @param vertexCount celkový počet vrcholů v grafu
* @param verticesList vektor s existujícími vrcholy
* @param sortedOrder tady se ukládá topologické uspořádání vrcholů
* @return Vrací true pokud je graf DAG, jinak false
*/
bool Dag(const vector<vector<int>> &graph, int &vertexCount, const vector<bool> &verticesList, vector<int> &sortedOrder)
{
    vector<int> inDegree(graph.size(), 0);

    for (int i = 0; i < graph.size(); i++)
    {
        for (int k = 0; k < graph[i].size(); k++)
        {
            int j = graph[i][k];

            inDegree[j]++;
        }
    }

    queue<int> myFront;
    int visitedCount = 0;

    for (int i = 0; i < graph.size(); i++)
    {
        if (verticesList[i] == true && inDegree[i] == 0)
        {
            myFront.push(i);
        }
    }

    while (!myFront.empty())
    {
        int i = myFront.front();
        myFront.pop();

        visitedCount++;

        sortedOrder.push_back(i);

        for (int k = 0; k < graph[i].size(); k++)
        {
            int j = graph[i][k];

            inDegree[j]--;
            if (inDegree[j] == 0)
            {
                myFront.push(j);
            }
        }
    }

    return (visitedCount == vertexCount);
}