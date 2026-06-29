#include <iostream>
#include <vector>
#include <string>
#include "generator.h"
#include "file_handler.h"
#include "brute_force_algorithm.h"
#include "result.h"
#include "nn_algorithm.h"
#include "rnn_algorithm.h"
#include "random_algorithm.h"

//inicjalizacja niezbędnych zmiennych i obiektów
std::vector<std::vector<int>> matrix;
FileHandler fileHandler;
Generator generator;
int verticesAmount;
std::string inputFile;

//funkcja wyświetlająca graf
void printGraph(std::vector<std::vector<int>> matrix){
    for(int i = 0; i < matrix.size(); i++){
        for(int j = 0; j < matrix.size(); j++){
            std::cout << matrix[i][j] << " ";
        }
        std::cout << "\n";
    }
}

//funkcja obsługująca rodzaj trybu wprowadzania danych
void handleInputData(int mode){
    if (mode == 1){
        //wczytanie danych z pliku
        std::cout << "Podaj nazwe pliku: \n";
        std::cin >> inputFile;
        std::cout << inputFile;
        fileHandler.load_data_from_file(inputFile);
        matrix = fileHandler.lastData;
    } else if (mode == 2){
        //wygenerowanie grafu o określonej liczbie wierzchołków
        std::cout << "Podaj liczbe wierzcholkow grafu: \n";
        std::cin >> verticesAmount;
        matrix = generator.generate(verticesAmount);
    } else if (mode == 3){
        //wczytanie danych z poprzedniego uruchomienia programu
        fileHandler.load_data_from_file("ostatnie dane.txt");
        matrix = fileHandler.lastData;
    } 
}

//funkcja wyświetlająca minimalną ścieżkę i jej koszt, a także czas wykonania algorytmu
void printResult(Result result){
    std::cout << "Minimalny koszt: " << result.cost << "\n";
        std::cout << "Minimalna sciezka: ";
        for (int i : result.path){
            std::cout << i << " ";
        }
        std::cout << "\n";
        std::cout << "Czas wykonania algorytmu: " << result.time_miliseconds << " us\n";
}

//inicjalizacja niezbędnych zmiennych i obiektów
    int mode;
    int version;
    int algorithm;
    
    BruteForce bruteForce;
    NN nn;
    RNN rnn;
    RandomAlgorithm randomAlgorithm;
    Result result;

void menu(){
        std::cout << "Dzien dobry, wybierz opcje: \n 1 - Wczytanie danych z pliku \n 2 - Wygenerowanie danych losowych \n 3 - Wczytanie ostatnich danych \n 4 - Zakoncz \n";
        std::cin >> mode;
        if(mode == 4){
            return;
        }
        //obsługa danych wejściowych
        handleInputData(mode);
        //wyświetlenie grafu
        printGraph(matrix);
        //wybór algorytmu
        std::cout << "Wybierz algorytm: 1 - Brute Force, 2 - NN, 3 - RNN, 4 - Random\n";
        std::cin >> algorithm;
        
        //wykonanie wybranego algorytmu
        if (algorithm == 1){
            result = bruteForce.executeAlgorithm(matrix);
        } else if (algorithm == 2){
            result = nn.executeAlgorithm(matrix);
        } else if (algorithm == 3){
            result = rnn.executeAlgorithm(matrix);
        } else if (algorithm == 4){
            //w przyadku algorytmu random niezbedne jest podanie liczby iteracji
            int iterations;
            std::cout << "Wprowadz liczbe iteracji algorytmu: \n";
            std::cin >> iterations;
            result = randomAlgorithm.executeAlgorithm(matrix, iterations);
        }
        //wyswietlenie wyniku działania algorytmu
        printResult(result);

        //zapis analizowanego grafu do pliku z ostatnio używanymi danymi wejściowymi
        fileHandler.save_data_to_file("ostatnie dane.txt", matrix);

        return;
}

int main(){
    
    //wybór wersji programu, wersja testowa służy do przeprowadzenia eksperymentu, wersja zwykla wykonuje wybrany algorytm jednokrotnie
    std::cout << "Wersja testowa - 1, wersja zwykla - 2\n";
    std::cin >> version;

    //wersja zwykła
    if (version == 2){
        while(!(mode==4)){
            menu();
        }
        
    //wersja do wykonania eksperymentu
    } else if (version == 1){
        
        //inicjalizacja tablicy z wartościami określającymi ilości wierzchołków analizowanych grafów
        std::vector<int> verticesAmounts = {9,10,11,12,13};
        //ilość instancji problemu per ilość wierzchołków
        int instancesAmount = 100;
        
        //główna pętla wykonawcza eksperymentu
        for (int i = 0; i < verticesAmounts.size(); i++){
            
            //nazwa pliku csv z wynikami dla danej liczby wierzchołków
            std::string filename = "Wynik_dla_N_" + std::to_string(verticesAmounts[i]) + ".csv";

            //stworzenie pliku, do którego zapisywane są wyniki
            std::ofstream writeResults;
            writeResults.open(filename);
            writeResults << "Number, Brute Force Cost, NN, RNN, Random\n";

            //pętla generująca instancje problemu i wykonująca algorytmy
            for (int j = 0; j < instancesAmount; j++){
                matrix = generator.generate(verticesAmounts[i]);

                writeResults << j+1 << ",";
                //wykonanie Brute-Force w celu uzyskania rozwiązania optymalnego będącego referencją dla kolejnych algorytmów
                int referenceCost = bruteForce.executeAlgorithm(matrix).cost;
                writeResults << referenceCost << ",";

                //obliczenie odchylenia dla algorytmu NN
                int costDifference = nn.executeAlgorithm(matrix).cost - referenceCost;
                writeResults << costDifference << ",";
                
                //obliczenie odchylenia dla algorytmu RNN
                costDifference = rnn.executeAlgorithm(matrix).cost - referenceCost;
                writeResults << costDifference << ",";

                //obliczenie odchylenia dla algorytmu Random
                costDifference = randomAlgorithm.executeAlgorithm(matrix,10).cost - referenceCost;
                writeResults << costDifference << "\n";
            }
            writeResults.close();
        }
        
        //wykonywanie eksperymentu dla algorytmu Brute-Force
        std::vector<int> verticesAmountsBruteForce = {8,9,10,11,12,13,14};
        int instancesBruteForce = 5;
        //utworzenie pliku do zapisu wyników
        std::ofstream writeBruteForceResult;
        writeBruteForceResult.open("Wynik_Brute_Force.csv");
        //wykonanie pętli dla każdej instancji
        for(int i = 0; i < instancesBruteForce; i++){
            writeBruteForceResult << i+1;
            //wykonanie algorytmu dla każdej liczby wierzchołkó w grafie
            for(int j = 0; j < verticesAmountsBruteForce.size(); j++){
                //wygenerowanie losowego grafu o zdefiniowanym rozmiarze
                matrix = generator.generate(verticesAmountsBruteForce[j]);
                //zwrócenie informacji o czasie wykonania algorytmu
                int time = bruteForce.executeAlgorithm(matrix).time_miliseconds;
                writeBruteForceResult << "," << time;
            }
            writeBruteForceResult << "\n";
        }
        writeBruteForceResult.close();   
    }
}