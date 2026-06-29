#pragma once
#include <vector>
#include <chrono>
#include <limits>
#include "result.h"

class NN{
    public:
    //Funkcja wykonująca algorytm
        Result executeAlgorithm(const std::vector<std::vector<int>>& matrix){

            //start pomiaru czasu
            auto time_start = std::chrono::high_resolution_clock::now();
            //inicjalizacja rozmiaru grafu
            int verticesAmount = matrix.size();
            //inicjalizacja listy z najlepszą ścieżką
            std::vector<int> bestPath;
            //inicjalizacja listy odwiedzonych wierzchołków
            std::vector<bool> visited(verticesAmount,false);
            //pierwszym bieżącym wierzchołkiem jest wierzchołek początkowy 0
            int current = 0;
            visited[current] = true;
            bestPath.push_back(current);
            //inicjalizacja zmiennej przechowującej łączny koszt ścieżki
            int totalCost = 0;
            
            //główna pętla wykonująca n-1 kroków algorytmu aż do odwiedzenia wszystkich wierzchołków
            for (int i = 1; i < verticesAmount; i++){
                int next = -1;
                int bestCost = std::numeric_limits<int>::max();
                //dla każdego dostępnego wierzchołka obliczamy koszt i sprawdzamy czy został wcześniej odwiedzony
                for (int j = 0; j < verticesAmount; j++){
                    if (!visited[j] && matrix[current][j] < bestCost){
                        bestCost = matrix[current][j];
                        next = j;
                    }
                }
                //dodanie wierzchołka do listy odwiedzonych i najleszego rozwiązania, aktualizacja dotychczasowego kosztu ścieżki i ostatnio odwiedzonego wierzchołka
                visited[next] = true;
                bestPath.push_back(next);
                totalCost += bestCost;
                current = next;
            }
            //dodanie kosztu drogi powrotnej do początkowego wierzchołka i dodanie tego wierzchołka do ścieżki
            totalCost += matrix[current][0];
            bestPath.push_back(0);
            //koniec pomiaru czasu
            auto time_end = std::chrono::high_resolution_clock::now();
            double time = std::chrono::duration<double,std::milli>(time_end-time_start).count();
            return {totalCost, bestPath, time};
        }
};