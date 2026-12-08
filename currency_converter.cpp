#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

//self-explanatory, copies the contents of a text file into the provided vector. each line of the file is it's own element within the vector.
//make sure the provided vector is completely empty, it WILL be CLEARED, so make sure it really is empty.
void file_to_vec(std::ifstream &file, std::vector<std::string> &empty_vec) {
    //clear vector
    empty_vec.clear();
    //shrink vector to save on memory and stuff.
    empty_vec.shrink_to_fit();
    std::string line;
    //adds each line of the file to the vector as a seperate element.
    empty_vec.push_back("\n");
    while (std::getline(file, line)) {
        //remember: vectors start at 0, text files start at 1.
        empty_vec.push_back(line);
    }
}

//obtains and returns the exchange rate of the provided currencies.
//obtains exchange rate data from its own seperate text file, remember to update this every once nad a while as exchange rates change.
double exchange_rate_finder (std::string currency_from, std::string currency_to, std::vector<std::string> vec) {
    double exchange_rate;
    std::string filename_2;
    //US Dollars
    if (currency_to == "USD") {filename_2 = "usd_exchange_rates.txt";}
    //Euro
    else if (currency_to == "EUR") {filename_2 = "eur_exchange_rates.txt";}
    //JP Yen
    else if (currency_to == "JPY") {filename_2 = "jpy_exchange_rates.txt";}
    //AU Dollars
    else if (currency_to == "AUD") {filename_2 = "aud_exchange_rates.txt";}
    //half-assed monkey-proofing.
    else {std::cout << "ERROR: that currency is not supported.\n"; abort();}

    //open corresponding exchange rate file.
    std::ifstream file_2(filename_2);
    file_to_vec(file_2, vec);
    file_2.close();

    //if % 2 = 0 then its even, else its odd.
    bool pt2_active = false;
    for (int i = 1; i < (vec.size()); i++) {

        //if line number is even
        if (i % 2 == 0) {

            //check if correct currency.
            if (currency_from == vec[i]) {
                //tells it it's okay to move on to the next step, which will require the line/element after this one to be being currently accessed.
                pt2_active = true;
            }
        };
        //grabs the exchange rate, needs pt2 active & be on an odd line.
        if (pt2_active == true && i % 2 == 1) {
            exchange_rate = std::stod(vec[i]);
            pt2_active = false;
            //return exchange_rate;
        }
    }
    return exchange_rate;
}

int main (int argc, char * argv[]) {
    //I can't pass a string into int main for some stupid fracking reason so here I am doing all this weird stuff instead.
    if (argc < 2) {
        //error
        std::cerr << "Usage: <filename>\n";
        return 1;
    }
    std::string filename_1 = argv[1]; // argv[0] is the program's own name
    //pass into main: std::string filename_1
    //std::string filename_1;
    //std::cin >> filename_1;
    std::vector<std::string> vec_1 = {};
    std::vector<std::string> vec_2 = {};

    //open file.
    std::ifstream file_1(filename_1);
    //convert to vector.
    file_to_vec(file_1, vec_1);
    //close file.
    file_1.close();
    
    //currency we're converting from.
    std::string currency_from = vec_1[1];
    //currency we're converting to.
    std::string currency_to = vec_1[3];
    double amnt = std::stod(vec_1[2]);
    //find the exchange rate.
    double exchange_rate = exchange_rate_finder(currency_from, currency_to, vec_1);
    //actual conversion.
    double result = (amnt * exchange_rate);
    
    //re-open original file, but instead of reading, this time we're writing.
    std::ofstream file_one(filename_1);
    if (file_one.is_open()) {
        //write result to original text file.
        file_one << std::fixed << std::setprecision(2) << currency_from << "\n" << amnt << "\n" << currency_to << "\n" << result; //<< "\n";
        //close file.
        file_one.close();
    }
}