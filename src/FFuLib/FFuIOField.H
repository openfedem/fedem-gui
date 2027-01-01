// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#ifndef FFU_IO_FIELD_H
#define FFU_IO_FIELD_H

#include "FFuLib/FFuBase/FFuComponentBase.H"
#include "FFaLib/FFaDynCalls/FFaDynCB.H"


/*!
  \brief A text field class, with extended checking of user input.
  \details Different value checking modes prevents entering illegal letters.

  \author Jacob Storen
  \date Dec 14 1998
*/

class FFuIOField : virtual public FFuComponentBase
{
public:
  FFuIOField();

  // Input control modes

  enum {NOCHECK, DOUBLECHECK, INTEGERCHECK};

  // Acceptance policy

  enum {ENTERONLY, FOCUSOUT, SMARTFOCUS};

  // Display modes for double

  enum {SCIFI, DECIMAL, AUTO};

  // Set checking mode and policy for when to call the Accept CB's

  void setInputCheckMode(int mode) { myInputCheckingMode = mode; }
  void setAcceptPolicy  (int mode) { myAcceptPolicy      = mode; }

  // Set double display mode and precision and the look of a zero value

  void setDoubleDisplayMode     (int mode) { myDoubleDisplayMode      = mode; }
  void setDoubleDisplayPrecision(int prec) { myDoubleDisplayPrecision = prec; }
  void setZeroDisplayPrecision  (int prec) { myZeroDisplayPrecision   = prec; }

  void setDoubleDisplayMode(int mode, int doublePrecision, int zeroPrecision)
  {
    myDoubleDisplayMode      = mode;
    myDoubleDisplayPrecision = doublePrecision;
    myZeroDisplayPrecision   = zeroPrecision;
  }

  /////////////////////////////////////////////////////
  //
  // Methods for UI Lib dependent class to reimplement :
  //

  // Highlight the text :

  virtual void highlight  () = 0;
  virtual void unHighlight() = 0;

  // Set and get string value :

  void setValue(const std::string& value);
  virtual void setValue(const char* value) = 0;
  virtual std::string getValue() const = 0;

  //////////////////////////////////////////////////////

  // Set Dynamic CB to be called when the user has accepted what he wrote :

  void setAcceptedCB(const FFaDynCB1<char*>& aDynCB);
  void setAcceptedCB(const FFaDynCB1<const std::string&>& aDynCB);
  void setAcceptedCB(const FFaDynCB1<double>& aDynCB);
  void setAcceptedCB(const FFaDynCB1<int>& aDynCB);

  // Access methods :

  double getDouble() const;
  int    getInt   () const;
  double getDoubleFromText() const;
  int    getIntFromText   () const;

  void setValue(double d);
  void setValue(int i);
  void setUseCustomBgColor(bool useBg) { useCustomBackgroundColor = useBg; }

  // Manual value checking. Use it to do final checking on the text :

  bool isInt() const;
  bool isDouble() const;
  bool isChanged() const { return IAmChanged > 0; }
  bool isEdited() const { return IAmChanged > 1; }

protected:

  // These must be called by UILib dependent subclass on appropriate times :

  void rtPressed();
  void tChanged(const std::string& s);
  void keybFocusOut(bool isReal); // "real" focus out means switching to
  void keybFocusIn();             // another widget, not to nothing

protected:

  // Used with value checking on every tChanged()

  std::string myLastValue;

  // Backup of value on focus in

  mutable double myLastValidDouble;
  mutable int    myLastValidInt;

  // Acceptance policy :

  int myAcceptPolicy;

  // Display and checking modes :

  int myInputCheckingMode;
  int myDoubleDisplayMode;
  int myDoubleDisplayPrecision;
  int myZeroDisplayPrecision;

  bool useCustomBackgroundColor;

private:

  // Callback pointers :

  FFaDynCB1<char*>              myTextAcceptedCB;
  FFaDynCB1<const std::string&> myStringAcceptedCB;
  FFaDynCB1<double>             myDoubleAcceptedCB;
  FFaDynCB1<int>                myIntAcceptedCB;

  // Status used internally in Acceptance policy :

  bool IAmGettingRealFocusIn;
  mutable char IAmChanged;
};

#endif
