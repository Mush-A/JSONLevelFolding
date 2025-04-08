//
// Created by MusharafAltaf-Synthe on 4/8/2025.
//
#include "JsonFolder.h"
#include "PluginInterface.h"
#include "Scintilla.h"
#include <windows.h>
#include <cstring>

extern NppData nppData;

void collapseJsonLevel2()
{
    ::MessageBoxA(NULL, "Command triggered!", "Test", MB_OK);

    int totalLines = ::SendMessage(nppData._scintillaMainHandle, SCI_GETLINECOUNT, 0, 0);
    int level = 0;
    bool inString = false;

    for (int i = 0; i < totalLines; ++i)
    {
        int lineLength = ::SendMessage(nppData._scintillaMainHandle, SCI_LINELENGTH, i, 0);
        if (lineLength == 0) continue;

        char* lineText = new char[lineLength + 1];
        ::SendMessage(nppData._scintillaMainHandle, SCI_GETLINE, i, (LPARAM)lineText);
        lineText[lineLength] = '\0';

        for (int j = 0; j < lineLength; ++j)
        {
            if (lineText[j] == '\"')
                inString = !inString;

            if (!inString)
            {
                if (lineText[j] == '{' || lineText[j] == '[')
                    level++;
                else if (lineText[j] == '}' || lineText[j] == ']')
                    level--;
            }
        }

        if (level == 2 && (strchr(lineText, '{') || strchr(lineText, '[')))
        {
            ::SendMessage(nppData._scintillaMainHandle, SCI_FOLDLINE, i, SC_FOLDACTION_CONTRACT);
        }

        delete[] lineText;
    }
}
