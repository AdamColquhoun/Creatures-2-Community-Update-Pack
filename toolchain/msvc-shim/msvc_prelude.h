// Force-included into every translation unit by the clang (MSVC ABI) build; see docs/BUILDING.md.
//
// MFC 4.2 declares CObject, CCmdTarget and CWnd with single inheritance, so a pointer to one of their member functions
// (the handlers in a message map) is 4 bytes, as the original executables expect. The reconstruction typedefs
// AFX_PMSG while CCmdTarget is still incomplete, so without these declarations clang would pick the general
// (larger) member-pointer representation.
#pragma once
class __single_inheritance CObject;
class __single_inheritance CCmdTarget;
class __single_inheritance CWnd;
