#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

class FileHandler{
    public:

    //tablica do przechowania danych z liku
        std::vector<std::vector<int>> lastData;

        //funkcja ładująca dane z pliku
        bool load_data_from_file(const std::string& filename){
            std::ifstream file(filename);

            if (file.bad()){
                std::cerr << "Blad otwierania pliku!\n";
                return false;
            }

            int verticesAmount;
            if (!(file >> verticesAmount)){
                std::cerr << "Blad odczytu!\n";
                return false;
            }
            if (!(verticesAmount > 0)){
                std::cerr << "Ilosc wierzcholkow w grafie nie jest dodatnia!\n";
            }

            lastData.clear();
            lastData.resize(verticesAmount, std::vector<int>(verticesAmount));

            //przejście przez wszystkie wiersze i kolumny pliku i wczytanie danych
            for(int i = 0; i < verticesAmount; i++){
                for(int j = 0; j < verticesAmount; j++){
                    if(!(file >> lastData[i][j])){
                        std::cerr << "Blad odczytu danych!\n";
                        return false;
                    }
                }
            }
            return true;
        }
        //funkcja zapisująca dane do pliku o podanej nazwie
        bool save_data_to_file(const std::string& filename, std::vector<std::vector<int>> matrix){
            if (matrix.empty()){
                std::cerr << "Brak danych do zapisania!\n";
                return false;
            }

            std::ofstream file(filename);
            if (file.bad()){
                std::cerr << "Nie mozna utworzyc pliku!\n";
                return false;
            }
            //zapis grafu do pliku txt
            int verticesAmount = matrix.size();
            file << verticesAmount << "\n";
            for(int i = 0; i < verticesAmount; i++){
                for(int j = 0; j < verticesAmount; j++){
                    file << matrix[i][j] << " ";
                }
                file << "\n";
            }
            return true;
        }
};