#pragma once
#include <vector>
#include <random>
#include <limits>
#include <algorithm>
#include <chrono>
#include "result.h"

class RandomAlgorithm{
    public:
    //funkcja wykonująca algorytm Random dla podanej liczby iteracji
        Result executeAlgorithm(const std::vector<std::vector<int>>& matrix, int iterations){

            //start pomiaru czasu
            auto time_start = std::chrono::high_resolution_clock::now();
            //generator liczb pseudolosowych
            std::mt19937 rng(std::random_device{}());
            //rozmiar grafu
            int verticesAmount = matrix.size();

            int bestCost = std::numeric_limits<int>::max();
            std::vector<int> bestPath;

            //uzupełnienie listy wierzchołków
            std::vector<int> vertices;
            for (int i = 1; i < verticesAmount; i++){
                vertices.push_back(i);
            }
            //wykonanie określonej liczby iteracji algorytmu
            for (int i = 0; i < iterations; i++){
                //przetasowanie tablicy z wierzchołkami w celu utworzenia losowej permutacji
                std::shuffle(vertices.begin(), vertices.end(), rng);

                int cost = 0;
                int prev = 0;

                //obliczenie kosztu ścieżki dla danej permutacji
                for (int v : vertices){
                    cost += matrix[prev][v];
                    prev = v;
                }
                //dodanie kosztu krawędzi powrotnej do wierchołka początkowego
                cost += matrix[prev][0];

                //jeżeli aktualna iteracja ma mniejszy koszt niż dotychczasowy najmniejszy koszt ścieżki, następuje aktualizacja najmniejszego kosztu i najkrótszej ściezki
                if (cost < bestCost){
                    bestCost = cost;
                    bestPath.clear();
                    bestPath.push_back(0);
                    for (int v : vertices) bestPath.push_back(v);
                    bestPath.push_back(0);

                }
            }
            //koniec pomiaru czasu
            auto time_end = std::chrono::high_resolution_clock::now();
            double time = std::chrono::duration<double,std::milli>(time_end-time_start).count();
            return {bestCost, bestPath, time};
        }
};