//  parser.hpp (MathCloud)
//  MathCloud — Math expression parser, evaluator and visualizer.
//
//  Copyright (C) 2026 Alexander Sharzhukov
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <https://www.gnu.org/licenses/>.

#pragma once
#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <algorithm>
#include <mathcloud/current/core/lexer.hpp>
#include <mathcloud/current/core/context.hpp>

class Parser {
public:
    Parser(std::string userDataLineInput) {
        m_customUserDataLine = m_userDataLineInput = userDataLineInput;
    }
    Parser() {
        m_userDataLineInput.clear();
        m_customUserDataLine.clear();
    }

    bool f_setUserDataLine(std::string userDataLineinput) {
        m_customUserDataLine = m_userDataLineInput = userDataLineinput;
        if (!(m_userDataLineInput.empty() && m_customUserDataLine.empty())) {
            return true;
        }
        return false;
    }

    std::string f_getUserDataLine() {
        return m_userDataLineInput;
    }

    std::string f_getCustomUserDataLine() {
        return m_customUserDataLine;
    }

    std::pair<std::string, std::string> f_getDoubleUserDataLine() {
        return {m_userDataLineInput, m_customUserDataLine};
    }


    std::pair<std::string, bool> f_launchParserCheckError(int i = -1) {
        //std::array<bool, 5> tmp_errorList;
        tmp_errorList.emplace_back(f_clearSpaceInLine());
        tmp_errorList.emplace_back(f_searchPunctsInLine());
        tmp_errorList.emplace_back(f_searchDublicateMathInLine());

        for (size_t i = 0; i < tmp_errorList.size(); i++) {
            if (tmp_errorList[i].second == false) {
                return {tmp_errorList[i].first, tmp_errorList[i].second};
            }
        }

        return {"Not find error in parser alg.", true};
    }

    std::vector<std::pair<std::string, bool>> f_getParserCheckError() {
        return tmp_errorList;
    }

    void f_launchParserCompactToken() {
        char buildLineForToken;
        for (size_t i = 0, j = 0; i < m_customUserDataLine.size(); i++) {
            if (!j) { m_compactToken.push_back(""); }
            buildLineForToken = m_customUserDataLine[i];
            if (m_customUserDataLine[i + 1] == std::isdigit(buildLineForToken) || m_customUserDataLine[i + 1] == f_isDot(buildLineForToken)) {
                m_compactToken[j] += buildLineForToken;
            }
            else if (m_customUserDataLine[i + 1] == std::isalpha(buildLineForToken)) {
                m_compactToken[j] += buildLineForToken;
            }
            else if (m_customUserDataLine[i + 1] == f_isMath(buildLineForToken)) {
                m_compactToken[j] += buildLineForToken;
            }
            else {
                m_compactToken[j] += buildLineForToken;
                if((i + 1) < m_customUserDataLine.size()) {
                    m_compactToken.push_back("");
                    j++;
                }
            }
        }
    }

    std::vector<std::string> f_getParserCompactToken() {
        return m_compactToken;
    }

    /*void f_launchParserGroupToken() {
        for (size_t i = 0; i < m_customUserDataLine.size(); i++) {
            m_groupToken.emplace_back(Token(i, m_compactToken[i], Token::f_findTokenKind(m_compactToken[i])));
        }
    }*/

private:
    bool f_isMath(char ch) {
        std::string tmp_searchMath = "/+-*=%^<>()[]{}!";
        return ((tmp_searchMath.find_first_of(ch) == std::string::npos) ? (false) : (true));
    }
    bool f_isDot(char ch) { return ((ch == '.') ? (true) : (false)); }

    std::pair<std::string, bool> f_clearSpaceInLine() {
        std::erase(m_customUserDataLine, ' ');
        if (m_customUserDataLine.find(' ') != std::string::npos) {
            return {"Don`t clear space in user line", false};
        }
        return {"Space clean in user line", true};
    }

    std::pair<std::string, bool> f_searchPunctsInLine() {
        std::string tmp_searchPuncts = "\"#$&';?@\\_`|~";
        if (m_customUserDataLine.find_first_of(tmp_searchPuncts) == std::string::npos) {
            return {"Don`t find punct in user line", true};
        }
        return {"Find punct in user line", false};

    }

    std::pair<std::string, bool> f_searchDublicateMathInLine() {
        std::string tmp_searchMathDubl = "/+-*=%^<>()[]{}!";
        struct PairDublicMath {
            size_t firstValue;
            size_t secondValue;
        };

        PairDublicMath pairDublicMath;

        for (size_t i = 0; i < m_customUserDataLine.size(); i++) {
            pairDublicMath.firstValue =
                m_customUserDataLine.find_first_of(tmp_searchMathDubl);
            pairDublicMath.secondValue =
                (m_customUserDataLine.find_first_of(tmp_searchMathDubl, pairDublicMath.firstValue + 1) - 1);
            if (pairDublicMath.firstValue == pairDublicMath.secondValue) {
                return {"Find dublicate math symbol in user line", false};
            }
        }
        return {"Don`t find dublicate math symbol in user line", true};
    }

    std::vector<std::pair<std::string, bool>> tmp_errorList;
    std::vector<Token> m_groupToken;
    std::vector<std::string> m_compactToken;
    std::string m_userDataLineInput;
    std::string m_customUserDataLine;
};
