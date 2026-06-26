/**
* @file dag.h
* @brief Hlavičkový soubor s deklaracemi funkcí pro práci s orientovanými acyklickými grafy 
*/
#pragma once

#include <string>
#include <vector>

/**
* @brief načte graf z .txt souboru
*/
std::vector<std::vector<int>> loadFile(const std::string &fileName, int &originalEdgeCount, int &vertexCount, std::vector<bool> &verticesList);

/**
* @brief kontroluje jestli je graf DAG
*/
bool Dag(const std::vector<std::vector<int>> &graph, int &vertexCount, const std::vector<bool> &verticesList, std::vector<int> &sortedOrder);
