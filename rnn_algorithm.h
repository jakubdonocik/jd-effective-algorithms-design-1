#pragma once
#include <vector>
#include <limits>
#include <chrono>
#include "result.h"

class RNN{
    //inicjalizacja zmiennych przechowujących najleszy koszt i ścieżkę
    int bestCost;
    std::vector<int> bestPath;

    //implementacja przeszukiwania w głąb
    void dfs(const std::vector<std::vector<int>>& matrix,
             int current,
             int start,
             std::vector<bool>& visited,
             std::vector<int>& path,
             int currentCost) {
        //liczba wierzchołków
        int n = matrix.size();

        //jeżeli odwiedzono wszystkie wierzchołki następuje aktualizacja kosztu przez dodanie krawędzi powrotnej do początku
        if (path.size() == n) {
            int totalCost = currentCost + matrix[current][start];
            //jeżeli bieżący koszt jest mniejszy od dotychczasowego najmniejszego kosztu ścieżki, następuje aktualizacja kosztu i ścieżki
            if (totalCost < bestCost) {
                bestCost = totalCost;
                bestPath = path;
                bestPath.push_back(start);
            }
            return;
        }

        //znalezienie dostępnej z aktualnego wierzchołka krawędzi o najmniejszej wadze i zapisanie jej kosztu
        int minCost = std::numeric_limits<int>::max();
        for (int j = 0; j < n; j++) {
            if (!visited[j] && matrix[current][j] != -1 && matrix[current][j] < minCost) {
                minCost = matrix[current][j];
            }
        }

        //znalezienie wszystkich dostępnych krawędzi o minimalnej wadze (remisów)
        for (int j = 0; j < n; j++) {
            if (!visited[j] && matrix[current][j] == minCost) {

                //dodanie wierzchołka do odwiedzonych i do ścieżki
                visited[j] = true;
                path.push_back(j);
                
                //rekurencyjne wywołanie funkcji dfs i dalsze przeszukiwanie wgłąb
                dfs(matrix, j, start, visited, path,
                    currentCost + matrix[current][j]);

                //backtracking, przejście do poprzedniego stanu
                visited[j] = false;
                path.pop_back();
            }
        }
    }
    public:
        Result executeAlgorithm(const std::vector<std::vector<int>>& matrix){

            //start pomiaru czasu
            auto time_start = std::chrono::high_resolution_clock::now();
            int n = matrix.size();

            bestCost = std::numeric_limits<int>::max();
            bestPath.clear();

        //wykonanie algorytmu dla każdego wierzchołka jako punktu startowego
        for (int start = 0; start < n; start++) {
            //inicjalizacja listy odwiedzonych i aktualnej ścieżki
            std::vector<bool> visited(n, false);
            std::vector<int> path;
            //dodanie bieżącego wierzchołka do listy odwiedzonych oraz ścieżki
            visited[start] = true;
            path.push_back(start);

            //przeszukiwanie wgłąb
            dfs(matrix, start, start, visited, path, 0);
        }
            auto time_end = std::chrono::high_resolution_clock::now();
            double time = std::chrono::duration<double,std::milli>(time_end-time_start).count();
            return {bestCost, bestPath, time};
        }
};