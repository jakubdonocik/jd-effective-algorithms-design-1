#pragma once
#include <vector>
#include <algorithm>
#include <limits>
#include <chrono>
#include "result.h"

class BruteForce{
    public:
    //funkcja wykonująca algorytm
    Result executeAlgorithm(const std::vector<std::vector<int>>& matrix){

        //start pomiaru czasu
        auto time_start = std::chrono::high_resolution_clock::now();

        //liczba wierzchołków
        int verticesAmount = matrix.size();
        //koszt rozwiązania optymalnego
        int bestTotalCost = std::numeric_limits<int>::max();
        //przebieg najtańszej ścieżki
        std::vector<int> bestPath;

        //stworzenie listy z wierzchołkami
        std::vector<int> vertices;
        for(int i = 1; i < verticesAmount; i++){
            vertices.push_back(i);
        }

        //wykonujemy do while, żeby uniknąć przeskoku do następnej permutacji przed wykonaniem pętli, nie pomijamy pierwszej permutacji
        do {
            //inicjalizacja zmiennych przechowujących aktualny koszt i poprzedni wierzchołek
            int currentCost = 0;
            int previous = 0;

            //obliczenie kosztu aktualnej ścieżki
            for(int i : vertices){
                currentCost += matrix[previous][i];
                previous = i;
            }

            //dodanie kosztu krawędzi powrotnej do wierzchołka początkowego
            currentCost += matrix[previous][0];

            //jeśli koszt mniejszy od dotychczasowego najmniejszego, aktualizacja najlepszego kosztu i ścieżki
            if (currentCost < bestTotalCost){
                bestTotalCost = currentCost;

                bestPath.clear();
                bestPath.push_back(0);
                for(int i : vertices){
                    bestPath.push_back(i);
                }
                bestPath.push_back(0);
            }
            
        //generowanie następnej permutacji tak długo aż nie skończą się permutacje danej instancji problemu
        }  while (std::next_permutation(vertices.begin(), vertices.end()));

        //koniec pomiaru czasu wykonania algorytmu
        auto time_end = std::chrono::high_resolution_clock::now();

        double time = std::chrono::duration<double,std::micro>(time_end-time_start).count();
        return {bestTotalCost, bestPath, time};
    }
};