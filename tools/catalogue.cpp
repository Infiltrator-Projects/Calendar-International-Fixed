// SPDX-License-Identifier: GPL-3.0-or-later
// Build-only compiler for the provider's single-line, literal PO names.
// Fail on omissions and stale keys. No gettext database is opened at runtime.
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
using std::string;
using Row = std::vector<unsigned>;
static void require(bool ok, const string& reason) {
    if (!ok) throw std::runtime_error(reason);
}
static std::vector<string> lines(const string& file) {
    std::ifstream in(file);
    std::vector<string> output;
    for (string s; std::getline(in,s);) if (!s.empty()) output.push_back(s);
    require(in.eof() && !output.empty(),file);
    return output;
}
// Accept complete Unicode scalar values only. Labels are copied by byte
// count at runtime so invalid or overlong encodings must fail here.
static bool utf8(const string& text) {
    for (size_t i=0; i<text.size();) {
        auto lead=static_cast<unsigned char>(text[i++]);
        if (lead<128) {
            if (lead<32 || lead==127) return false;
            continue;
        }
        if (lead<0xc2 || lead>0xf4) return false;
        const int tails=lead<0xe0?1:(lead<0xf0?2:3);
        for (int k=0;k<tails;++k) {
            if (i==text.size()) return false;
            auto b=static_cast<unsigned char>(text[i++]);
            if ((b & 0xc0)!=0x80) return false;
            if (k==0 && ((lead==0xe0 && b<0xa0) || (lead==0xed && b>=0xa0) ||
                         (lead==0xf0 && b<0x90) || (lead==0xf4 && b>=0x90))) return false;
        }
    }
    return true;
}
static string literal(const string& line, const string& prefix) {
    require(line.starts_with(prefix) && line.size() > prefix.size() && line.back()=='"',line);
    string text=line.substr(prefix.size(),line.size()-prefix.size()-1);
    require(text.find_first_of("\\\"")==string::npos && text.size()<=64,line);
    require(utf8(text),line);
    return text;
}
static std::map<string,string> load(const string& language) {
    std::map<string,string> messages;
    string key;
    bool header=true;
    for(const auto& s:lines("i18n/"+language+".po")) {
        if (s[0]=='#') continue;
        if (s.starts_with("msgid ")) {
            require(key.empty(),language+" missing value");
            key=literal(s,"msgid \"");
            if (!key.empty()) header=false;
        } else if (s.starts_with("msgstr ")) {
            const auto value=literal(s,"msgstr \"");
            if (header && value.empty()) continue;
            require(!key.empty() && !value.empty() && messages.emplace(key,value).second,language+" "+key);
            key.clear();
        } else require(header && s[0]=='"',language+" "+s);
    }
    require(key.empty(),language+" missing translation");
    return messages;
}
int main() try {
    const auto keys=lines("i18n/names.txt"),languages=lines("i18n/LINGUAS");
    require(std::set<string>(keys.begin(),keys.end()).size()==keys.size(),"duplicate name");
    std::map<string,unsigned> offsets;
    std::vector<Row> rows;
    std::map<string,unsigned> locales;
    string bytes;
    for(const auto& lang:languages) {
        const auto table=load(lang);
        require(table.size()==keys.size(),lang+" unexpected key count");
        Row row;
        for(const auto& k:keys) {
            require(table.contains(k),lang+" missing "+k);
            const string& name=table.at(k);
            if (lang.starts_with("en_")) require(name==k,lang+" differs from "+k);
            const auto [it,added]=offsets.emplace(name,bytes.size());
            if(added) bytes+=name+'\0';
            row.push_back(it->second);
        }
        const auto at=std::find(rows.begin(),rows.end(),row);
        const unsigned index=static_cast<unsigned>(at-rows.begin());
        if (at==rows.end()) rows.push_back(row);
        require(locales.emplace(lang,index).second,"duplicate language");
    }
    require(bytes.size()<65536 && locales.size()==10 && locales.contains("en_AU"),"catalogue size");
    std::cout<<"// Generated from i18n/*.po\nnamespace labels {\ninline constexpr char pool[] =\n\"";
    for(unsigned char c:bytes) {
        if (!c) std::cout<<"\\000";
        else std::cout<<static_cast<char>(c);
    }
    std::cout<<"\";\ninline constexpr unsigned short offsets[]["<<keys.size()<<"]={\n";
    for (const auto& r:rows) {
        std::cout<<"    {";
        for(auto i:r) std::cout<<i<<",";
        std::cout<<"},\n";
    }
    std::cout<<"};\ninline constexpr unsigned fallback="<<locales.at("en_AU")<<";\n"
             <<"inline constexpr unsigned count="<<rows.size()<<";\n";
    std::map<string,unsigned> codes;
    for(const auto& [language,i]:locales) {
        const auto code=language.substr(0,2);
        require(code.size()==2 && code.find_first_not_of("abcdefghijklmnopqrstuvwxyz")==string::npos,"language");
        require(!codes.contains(code) || codes[code]==i,"ambiguous regional catalogue");
        codes[code]=i;
    }
    std::cout<<"constexpr int lookup(unsigned code) noexcept {switch(code){\n";
    for (const auto& [code,i]:codes)
        std::cout<<"case '"<<code[0]<<"'*256+'"<<code[1]<<"':return "<<i<<";\n";
    std::cout<<"default:return -1;}}\n}\n";
    return !std::cout;
} catch(const std::exception& e) {
    std::cerr<<"Cannot build translated labels: "<<e.what()<<'\n'; return 1;
}
