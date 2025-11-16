// Info01.cpp : Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.
//

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <vector>



bool toBool(const std:: string& s) {           //string nach bool
   std:: string lower = s;
   std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
   if (lower == "true" || lower == "on") {
       return true;
   }
 return false;
}
double toDouble(const std::string& s) {      //String nach double
    return std::stod(s);
}
std::vector<double> toDoubleArray(const std::string& s) {

    std::vector<double> result;
    std::istringstream iss(s);
    std::string token;

    while (iss >> token) { // Trennt die spaces
        result.push_back(toDouble(token));
    }
    return result;
}


std::string trim(const std::string& s) {     //Trimfunktion, gibt Zeilen als Strings back
    size_t start= s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::unordered_map<std::string, std::string> loadConfig(const std::string& filename) {

    std::unordered_map<std::string, std::string> config;
    std::ifstream file(filename);

    if (!file) {
        std::cerr << "Fehler: Datei konnte nicht geoeffnet werden!\n";
        return config;
    }
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') // Leerzeilen und Kommentare skippen
            continue;

        //Key-Value Operation mit = Split

        size_t posi = line.find('=');
        if (posi == std::string::npos)
            continue; //Ausgabe nicht so sinnvoll wegen falscher Zeile

        std::string key = trim(line.substr(0, posi));
        std::string value = trim(line.substr(posi + 1));

        config[key] = value;


    }
    return config; // config wird hier geschlossen sozusagen
}





int main()
{
    std::unordered_map<std::string, std::string> config = loadConfig("config.txt");
    
    bool eversion = toBool(config["ewversion0"]);
    double dv = toDouble(config["dv0"]);
    double pc = toDouble(config["pc0"]);
    double pp = toDouble(config["pp0"]);
    double dp = toDouble(config["dp0"]);
    std::vector<double> g = toDoubleArray(config["g0"]);

    if (eversion) {
        std::cout << "Dyn Viskositaet= "<<dv <<std::endl;
        std::cout << "Dichte Zelle= "<< pc <<std::endl;
        std::cout << "Dichte Partikel= "<< pp <<std::endl;
        std::cout << "Durchmesser Partikel= "<< dp <<std::endl;
        std::cout << "Vektor von g=[ " ;
        for (double val : g) std::cout << val << " ";
        std::cout << "]\n";

    }



    return 0;
}

// Programm ausführen: STRG+F5 oder Menüeintrag "Debuggen" > "Starten ohne Debuggen starten"
// Programm debuggen: F5 oder "Debuggen" > Menü "Debuggen starten"

// Tipps für den Einstieg: 
//   1. Verwenden Sie das Projektmappen-Explorer-Fenster zum Hinzufügen/Verwalten von Dateien.
//   2. Verwenden Sie das Team Explorer-Fenster zum Herstellen einer Verbindung mit der Quellcodeverwaltung.
//   3. Verwenden Sie das Ausgabefenster, um die Buildausgabe und andere Nachrichten anzuzeigen.
//   4. Verwenden Sie das Fenster "Fehlerliste", um Fehler anzuzeigen.
//   5. Wechseln Sie zu "Projekt" > "Neues Element hinzufügen", um neue Codedateien zu erstellen, bzw. zu "Projekt" > "Vorhandenes Element hinzufügen", um dem Projekt vorhandene Codedateien hinzuzufügen.
//   6. Um dieses Projekt später erneut zu öffnen, wechseln Sie zu "Datei" > "Öffnen" > "Projekt", und wählen Sie die SLN-Datei aus.
