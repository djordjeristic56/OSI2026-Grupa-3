#include "casvoznje.h"

CasVoznje::CasVoznje(int id, int kandidatId, int instruktorId, int voziloId,
                     const std::string &datum, const std::string &vrijemePocetka,
                     StatusCasa status, const std::string &razlog, const std::string &biljeska)
    : id(id), kandidatId(kandidatId), instruktorId(instruktorId), voziloId(voziloId), datum(datum),
      vrijemePocetka(vrijemePocetka), status(status), razlog(razlog), biljeska(biljeska)
{
}

void CasVoznje::setVoziloId(int voziloId)
{
    this->voziloId = voziloId;
}

void CasVoznje::setStatus(StatusCasa status)
{
    this->status = status;
}

void CasVoznje::setRazlog(const std::string &razlog)
{
    this->razlog = razlog;
}

void CasVoznje::setBiljeska(const std::string &biljeska)
{
    this->biljeska = biljeska;
}
