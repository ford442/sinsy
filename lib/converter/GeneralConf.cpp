/* ----------------------------------------------------------------- */
/*           The HMM-Based Singing Voice Synthesis System "Sinsy"    */
/*           developed by Sinsy Working Group                        */
/*           http://sinsy.sourceforge.net/                           */
/* ----------------------------------------------------------------- */
/*                                                                   */
/*  Copyright (c) 2009-2015  Nagoya Institute of Technology          */
/*                           Department of Computer Science          */
/*                                                                   */
/* All rights reserved.                                              */
/*                                                                   */
/* Redistribution and use in source and binary forms, with or        */
/* without modification, are permitted provided that the following   */
/* conditions are met:                                               */
/*                                                                   */
/* - Redistributions of source code must retain the above copyright  */
/*   notice, this list of conditions and the following disclaimer.   */
/* - Redistributions in binary form must reproduce the above         */
/*   copyright notice, this list of conditions and the following     */
/*   disclaimer in the documentation and/or other materials provided */
/*   with the distribution.                                          */
/* - Neither the name of the Sinsy working group nor the names of    */
/*   its contributors may be used to endorse or promote products     */
/*   derived from this software without specific prior written       */
/*   permission.                                                     */
/*                                                                   */
/* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND            */
/* CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,       */
/* INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF          */
/* MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE          */
/* DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS */
/* BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,          */
/* EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED   */
/* TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     */
/* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON */
/* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,   */
/* OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY    */
/* OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE           */
/* POSSIBILITY OF SUCH DAMAGE.                                       */
/* ----------------------------------------------------------------- */

#include "GeneralConf.h"
#include "util_log.h"
#include "util_converter.h"
#include "StringTokenizer.h"
#include "Configurations.h"
#include <map>
#include <set>
#include <fstream>
#include <algorithm>

namespace sinsy
{

class GeneralConf::Impl
{
public:
    typedef std::map<std::string, std::vector<PhonemeInfo> > PhonemeMap;
    PhonemeMap phonemeMap;
    std::string silPhoneme;
    std::set<std::string> vowels;

    Impl() : silPhoneme("sil") {}
};

GeneralConf::GeneralConf() : impl(new Impl)
{
}

GeneralConf::~GeneralConf()
{
    delete impl;
}

bool GeneralConf::read(const std::string& table, const std::string& conf, const std::string& macron)
{
    // Read config file
    Configurations config;
    if (!config.read(conf)) {
        ERR_MSG("Cannot read config file : " << conf);
        return false;
    }

    std::string vowelsStr = config.get("VOWELS");
    if (!vowelsStr.empty()) {
        StringTokenizer st(vowelsStr, ",");
        for (size_t i = 0; i < st.size(); ++i) {
            std::string v = st.at(i);
            // trim spaces if any (though StringTokenizer might not, assuming no spaces in config)
            impl->vowels.insert(v);
        }
    }

    std::ifstream ifs(table.c_str());
    if (!ifs) {
        ERR_MSG("Cannot open " << table);
        return false;
    }

    std::string line;
    while (getline(ifs, line)) {
        StringTokenizer tokenizer(line, " ");
        if (tokenizer.size() < 2) continue;

        std::string word = tokenizer.at(0);
        std::vector<PhonemeInfo> phonemes;
        for (size_t i = 1; i < tokenizer.size(); ++i) {
            std::string p = tokenizer.at(i);
            std::string type = PhonemeInfo::TYPE_CONSONANT;
            if (impl->vowels.find(p) != impl->vowels.end()) {
                type = PhonemeInfo::TYPE_VOWEL;
            }
            phonemes.push_back(PhonemeInfo(type, p));
        }
        impl->phonemeMap[word] = phonemes;
    }
    return true;
}

bool GeneralConf::convert(const std::string& enc, ConvertableList::iterator begin, ConvertableList::iterator end) const
{
    for (ConvertableList::iterator itr = begin; itr != end; ++itr) {
        IConvertable* convertable = *itr;
        const std::string& lyric = convertable->getLyric();

        GeneralConf::Impl::PhonemeMap::const_iterator mapItr = impl->phonemeMap.find(lyric);
        if (mapItr != impl->phonemeMap.end()) {
            convertable->addInfo(mapItr->second, "ENG", "");
        }
    }
    return true;
}

std::string GeneralConf::getSilStr() const
{
    return impl->silPhoneme;
}

};
