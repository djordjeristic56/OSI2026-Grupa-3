#pragma once
#include <chrono>
#include <string>

// Folder je zakljucan dok objekat postoji, pa drugi program za to vrijeme ne moze upisivati (NFZ-13)
class Zakljucavanje
{
private:
    std::string putanja; // folder "zakljucano" unutar zadanog foldera
    std::chrono::seconds zaostaoPoslije;

    bool zaostao() const; // true ako je folder "zakljucano" stariji od zaostaoPoslije

public:
    // Ceka najvise 5 sekundi, a zatim baca std::runtime_error. Drugi parametar se mijenja samo u testovima
    explicit Zakljucavanje(const std::string &folder = "podaci", std::chrono::seconds zaostaoPoslije = std::chrono::seconds(60));
    ~Zakljucavanje(); // otkljucava

    // Kopija bi otkljucala folder prije vremena
    Zakljucavanje(const Zakljucavanje &) = delete;
    Zakljucavanje &operator=(const Zakljucavanje &) = delete;
};
