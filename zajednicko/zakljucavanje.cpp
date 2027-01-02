#include "zakljucavanje.h"
#include <filesystem>
#include <stdexcept>
#include <thread>

static const std::chrono::seconds NAJDUZE_CEKANJE(5);
static const std::chrono::milliseconds PAUZA(100);

Zakljucavanje::Zakljucavanje(const std::string &folder, std::chrono::seconds zaostaoPoslije)
    : putanja(folder + "/zakljucano"), zaostaoPoslije(zaostaoPoslije)
{
    auto krajCekanja = std::chrono::steady_clock::now() + NAJDUZE_CEKANJE;
    std::error_code greska;
    while (!std::filesystem::create_directory(putanja, greska))
    {
        if (zaostao()) // ostao je od programa koji se srusio
        {
            std::filesystem::remove(putanja, greska);
        }
        if (std::chrono::steady_clock::now() >= krajCekanja)
        {
            throw std::runtime_error("Podaci su trenutno zauzeti. Pokušajte ponovo.");
        }
        std::this_thread::sleep_for(PAUZA);
    }
}

Zakljucavanje::~Zakljucavanje()
{
    std::error_code greska;
    std::filesystem::remove(putanja, greska);
}

bool Zakljucavanje::zaostao() const
{
    std::error_code greska;
    auto napravljen = std::filesystem::last_write_time(putanja, greska);
    if (greska) // drugi program ga je mozda upravo obrisao
    {
        return false;
    }
    return std::filesystem::file_time_type::clock::now() - napravljen > zaostaoPoslije;
}
