#pragma once
#include <random>
#include <vector>

class Generator{

    //definicja zakresu wag
    const int minWeight = 1;
    const int maxWeight = 100;
    
    public:
        //metoda generująca losowy graf o zadanej liczbie wierzchołków
        std::vector<std::vector<int>> generate(int verticesAmount){

            //rozkład jednostajny liczb całkowitych ze zdefiniowanego zakresu wag 
            std::uniform_int_distribution<int> distribution(minWeight, maxWeight);
            //generator liczb pseudolosowych
            std::mt19937_64 generator{std::random_device{}()};
            //utworzenie macierzy
            std::vector<std::vector<int>> matrix(verticesAmount, std::vector<int>(verticesAmount));

            //załadowanie wartości kosztów krawędzi do macierzy grafu
            for(int i = 0; i < verticesAmount; i ++){
                for(int j = 0; j < verticesAmount; j++){
                    if (i == j){
                        matrix[i][j] = -1;
                    }
                    //wygenerowanie losowej liczby całkowitej
                    else matrix[i][j] = distribution(generator);
                }
            }
            return matrix;
        }

};
