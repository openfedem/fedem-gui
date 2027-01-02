// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include "FFuLib/FFuIOField.H"
#include "FFaLib/FFaString/FFaStringExt.H"

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cfloat>
#include <cmath>


namespace
{
  // Field value checking interface

  enum { INTEGER, FLOAT, DOUBLE};
  enum { CH_TEMP, CH_FINAL };
  enum { STR_OK, STR_EMPTY, STR_GARBAGE, STR_LARGE, STR_SMALL };

  // Internal methods for value checking and modifing the look of a double

  char* removeWhiteSpace(const std::string& instr)
  {
    const size_t nin = instr.size();
    constexpr size_t nout = BUFSIZ;
    static char outstr[nout];

    size_t i, j;
    for (i = j = 0; i < nin && j < nout; i++)
      if (!isspace(instr[i]))
        outstr[j++] = instr[i];

    outstr[j < nout ? j : nout-1] = '\0';
    return outstr;
  }

  int checkValue(const std::string& str, int type, int check)
  {
    // This algorithm was provided by NSS

    const char* cstr = removeWhiteSpace(str); // To account for digit grouping

    // Check if we got a sign
    const size_t nchar = strlen(cstr);
    size_t i = (nchar > 0 && (cstr[0] == '-' || cstr[0] == '+')) ? 1 : 0;
    if (nchar == i) // Is this empty ?
      return check == CH_TEMP ? STR_OK : STR_EMPTY;

    size_t j;
    bool point = true;
    int  isign = 1, exp = 0;

    switch (type) {
    case FLOAT:
    case DOUBLE:
      // Now we want to start on the digits,
      // but it might be a decimal-point there
      point = false;
      for (j = i; j < nchar; j++) // Go through the rest of cstr
        if (cstr[j] == '.')
        {
          if (point) return STR_GARBAGE; // If we get two points then error
          point = true; // We found the first decimal point
        }
        else if (!isdigit(cstr[j])) // Non-digit character (except '.'),
          break; // stop parsing (it might still be an 'e')

      // If the string stopped after sign, and this is a final check:
      if (j == i && check == CH_FINAL)
        return STR_GARBAGE;

      // If we stopped parsing just after the '.':
      if (j == i+1 && point)
        return check == CH_FINAL || j < nchar ? STR_GARBAGE : STR_OK;

      i = j; // Make i point to the start of the exponent value
      if (tolower(cstr[i]) == 'e')
      {
        if (cstr[++i] == '-')
          i++, isign = -1;
        else if (cstr[i] == '+')
          i++, isign = 1;

        for (j = i; j < nchar; j++) // integer (at least one digit)
          if (!isdigit(cstr[j]))
            return STR_GARBAGE;

        if (j > i && i < nchar)
          exp = isign*atol(cstr+i); // Translate the exponent number to int
        else if (check == CH_FINAL)
          return STR_GARBAGE; // Nothing after sign
      }
      else if (i < nchar) // If we are not on the end,
        return STR_GARBAGE; // there was garbage chars on the end

      // Check size
      if (double dec = atof(cstr); dec > 0.0)
        exp += static_cast<int>(log10(dec)); // Adjust exponent;

      if (type == FLOAT)
      {
        if (exp > FLT_MAX_10_EXP)
          return STR_LARGE;
        else if (exp < FLT_MIN_10_EXP)
          return STR_SMALL;
      }
      else
      {
        if (exp > DBL_MAX_10_EXP)
          return STR_LARGE;
        else if ( exp < DBL_MIN_10_EXP)
          return STR_SMALL;
      }
      break;

    case INTEGER:
      // Now only digits can be entered
      for (j = i; j < nchar; j++)
        if (!isdigit(cstr[j]))
          return STR_GARBAGE;
      break;

    default:
      return STR_GARBAGE;
    }

    return STR_OK;
  }
} // end anonymous namespace


FFuIOField::FFuIOField()
{
  this->myLastValidDouble = 0.0;
  this->myLastValidInt = 0;

  this->myAcceptPolicy = FFuIOField::ENTERONLY;
  this->myInputCheckingMode = FFuIOField::NOCHECK;
  this->myDoubleDisplayMode = FFuIOField::AUTO;
  this->myDoubleDisplayPrecision = 8;
  this->myZeroDisplayPrecision = 1;

  this->IAmGettingRealFocusIn = true;
  this->IAmChanged = false;
  this->useCustomBackgroundColor = false;
}


void FFuIOField::setValue(double d)
{
  switch (this->myDoubleDisplayMode)
    {
    case SCIFI:
      this->setValue(FFaNumStr(d, this->myDoubleDisplayPrecision,
			       this->myDoubleDisplayPrecision,
			       0.0, 0.0).c_str());
      break;

    case DECIMAL:
      this->setValue(FFaNumStr(d, this->myDoubleDisplayPrecision,
			       this->myDoubleDisplayPrecision,
			       1.0e+99, 0.0, true).c_str());
      break;

    default:
      this->setValue(FFaNumStr(d, this->myZeroDisplayPrecision,
			       this->myDoubleDisplayPrecision,
			       1.0e+7, 1.0e-5, true).c_str());
    }

  this->myLastValidDouble = d;
  this->myLastValue = this->getValue();
}


void FFuIOField::setValue(int i)
{
  this->setValue(FFaNumStr(i).c_str());
  this->myLastValidInt = i;
  this->myLastValue = this->getValue();
}


void FFuIOField::setValue(const std::string& value)
{
  this->setValue(value.c_str());
  this->IAmChanged = true;
  this->myLastValue = this->getValue();
}


double FFuIOField::getDouble() const
{
  if (this->IAmChanged && this->isDouble()) {
    this->myLastValidDouble = this->getDoubleFromText();
    this->IAmChanged = false;
  }
  return this->myLastValidDouble;
}

int FFuIOField::getInt() const
{
  if (this->IAmChanged && this->isInt()) {
    this->myLastValidInt = this->getIntFromText();
    this->IAmChanged = false;
  }
  return this->myLastValidInt;
}


double FFuIOField::getDoubleFromText() const
{
  const char* str = removeWhiteSpace(this->getValue());
  if ((strcmp(str,"") == 0) ||
      (strcmp(str,"0") == 0) ||
      (strcmp(str,"-0") == 0))
    return 0.0;

  return atof(str);
}

int FFuIOField::getIntFromText() const
{
  const char* str = removeWhiteSpace(this->getValue());
  if (strcmp(str,"") == 0)
    return 0;

  return atoi(str);
}


bool FFuIOField::isInt() const
{
  return (checkValue(this->getValue(),INTEGER,CH_FINAL) == STR_OK);
}

bool FFuIOField::isDouble() const
{
  return (checkValue(this->getValue(),DOUBLE,CH_FINAL) == STR_OK);
}


void FFuIOField::setAcceptedCB(const FFaDynCB1<char*>& aDynCB)
{
  this->myTextAcceptedCB = aDynCB;
}

void FFuIOField::setAcceptedCB(const FFaDynCB1<const std::string&>& aDynCB)
{
  this->myStringAcceptedCB = aDynCB;
}

void FFuIOField::setAcceptedCB(const FFaDynCB1<double>& aDynCB)
{
  this->myDoubleAcceptedCB = aDynCB;
}

void FFuIOField::setAcceptedCB(const FFaDynCB1<int>& aDynCB)
{
  this->myIntAcceptedCB = aDynCB;
}


void FFuIOField::tChanged(const std::string& s)
{
  this->IAmChanged = 2; // distinguish between editing and setValue()
  switch (this->myInputCheckingMode)
    {
    case DOUBLECHECK:
      switch (checkValue(s,DOUBLE,CH_TEMP))
	{
	case STR_OK:
	  this->myLastValue = s;
	  break;
	case STR_EMPTY:
	  this->setValue(0.0);
	  break;
	default:
	  std::cout << '\a' << std::flush;
	  this->setValue(this->myLastValue.c_str());
	}
      break;
    case INTEGERCHECK:
      switch (checkValue(s,INTEGER,CH_TEMP))
	{
	case STR_OK:
	  this->myLastValue = s;
	  break;
	case STR_EMPTY:
	  this->setValue(0);
	  break;
	default:
	  std::cout << '\a' << std::flush;
	  this->setValue(this->myLastValue.c_str());
	}
      break;
    default:
      this->myLastValue = s;
    }
}


void FFuIOField::keybFocusOut(bool isReal)
{
  switch (this->myAcceptPolicy)
    {
    case SMARTFOCUS:
      this->IAmGettingRealFocusIn = isReal;
      if (isReal) break;
    case FOCUSOUT:
      this->rtPressed();
    }
}


void FFuIOField::keybFocusIn()
{
  switch (this->myAcceptPolicy)
    {
    case SMARTFOCUS:
      if (!this->IAmGettingRealFocusIn) break;
    case FOCUSOUT:
      if (this->isDouble())
	this->myLastValidDouble = this->getDoubleFromText();
      if (this->isInt())
	this->myLastValidInt = this->getIntFromText();
    }
}


void FFuIOField::rtPressed()
{
  if (this->isDouble())
    {
      this->myLastValidDouble = this->getDoubleFromText();
      this->myDoubleAcceptedCB.invoke(this->getDouble());
    }
  else if (this->myInputCheckingMode == DOUBLECHECK)
    {
      std::cout << '\a' << std::flush;
      this->setValue(this->myLastValidDouble);
    }

  if (this->isInt())
    {
      this->myLastValidInt = this->getIntFromText();
      this->myIntAcceptedCB.invoke(this->getInt());
    }
  else if (this->myInputCheckingMode == INTEGERCHECK)
    {
      std::cout << '\a' << std::flush;
      this->setValue(this->myLastValidInt);
    }

  std::string myText = this->getValue();
  this->myTextAcceptedCB.invoke(const_cast<char*>(myText.c_str()));
  this->myStringAcceptedCB.invoke(myText);

  this->IAmChanged = false;
}
