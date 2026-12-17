#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <tuple>
#include <cctype>
#include <cstdlib>

static std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

static bool isValidFloatNoExp(const std::string& tok) {
    if (tok.empty()) return false;
    size_t i = 0;
    if (tok[i] == '+' || tok[i] == '-') {
        ++i;
        if (i == tok.size()) return false;
    }
    bool hasDigit = false;
    bool hasDot = false;
    for (; i < tok.size(); ++i) {
        char c = tok[i];
        if (std::isdigit(static_cast<unsigned char>(c))) {
            hasDigit = true;
        } else if (c == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

static bool isValidSignedInt(const std::string& tok, long long& outVal) {
    if (tok.empty()) return false;
    size_t i = 0;
    if (tok[i] == '+' || tok[i] == '-') {
        ++i;
        if (i == tok.size()) return false;
    }
    for (; i < tok.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(tok[i]))) return false;
    }
    try {
        size_t idx = 0;
        long long v = std::stoll(tok, &idx, 10);
        if (idx != tok.size()) return false;
        outVal = v;
        return true;
    } catch (...) {
        return false;
    }
}

struct CoinParsed {
    bool hasP = false;
    long long p = 0;
    bool hasT = false;
    long long t = 0;
    bool hasN = false;
    long long n = 0;
};

static bool parseCoinToken(const std::string& tok, CoinParsed& out) {
    if (tok.empty()) return false;
    // Formes acceptées : p, p/t, p//n, p/t/n
    std::vector<std::string> parts;
    size_t start = 0;
    while (true) {
        size_t slash = tok.find('/', start);
        if (slash == std::string::npos) {
            parts.push_back(tok.substr(start));
            break;
        }
        parts.push_back(tok.substr(start, slash - start));
        start = slash + 1;
    }

    if (parts.size() > 3) return false;

    if (parts.size() == 1) {
        long long vp = 0;
        if (!isValidSignedInt(parts[0], vp)) return false;
        out.hasP = true;
        out.p = vp;
        out.hasT = false;
        out.hasN = false;
        return true;
    }

    if (parts.size() == 2) {
        long long vp = 0, vt = 0;
        if (!isValidSignedInt(parts[0], vp)) return false;
        if (!isValidSignedInt(parts[1], vt)) return false;
        out.hasP = true;
        out.p = vp;
        out.hasT = true;
        out.t = vt;
        out.hasN = false;
        return true;
    }

    // parts.size() == 3 : p/t/n ou p//n
    long long vp = 0, vn = 0;
    if (!isValidSignedInt(parts[0], vp)) return false;
    if (!isValidSignedInt(parts[2], vn)) return false;

    out.hasP = true;
    out.p = vp;
    out.hasN = true;
    out.n = vn;

    if (parts[1].empty()) {
        out.hasT = false;
    } else {
        long long vt = 0;
        if (!isValidSignedInt(parts[1], vt)) return false;
        out.hasT = true;
        out.t = vt;
    }
    return true;
}

static bool resolveIndex(long long rawIdx, size_t listSize, long long& outResolved1Based) {
    if (rawIdx == 0 || listSize == 0) return false;
    long long idx0 = -1;
    if (rawIdx > 0) {
        idx0 = rawIdx - 1;
    } else {
        idx0 = static_cast<long long>(listSize) + rawIdx;
    }
    if (idx0 < 0 || idx0 >= static_cast<long long>(listSize)) {
        return false;
    }
    outResolved1Based = idx0 + 1;
    return true;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    size_t posCount = 0;
    size_t uvCount = 0;
    size_t normCount = 0;
    long long sommetsCount = 0;
    long long trianglesCount = 0;
    long long defautsCount = 0;

    std::map<std::tuple<long long, long long, long long>, long long> vertexMap;

    std::string line;
    long long lineNum = 0;

    while (std::getline(std::cin, line)) {
        ++lineNum;
        std::istringstream iss(line);
        std::string kind;
        if (!(iss >> kind)) {
            continue;
        }

        if (kind == "v" || kind == "vn") {
            std::vector<std::string> nums;
            std::string tok;
            while (iss >> tok) {
                nums.push_back(tok);
            }
            if (nums.size() < 3 ||
                !isValidFloatNoExp(nums[0]) ||
                !isValidFloatNoExp(nums[1]) ||
                !isValidFloatNoExp(nums[2])) {
                std::cout << "LIGNE " << lineNum << " DONNEE INCOMPLETE\n";
                ++defautsCount;
                continue;
            }
            if (kind == "v") ++posCount;
            else ++normCount;
        } else if (kind == "vt") {
            std::vector<std::string> nums;
            std::string tok;
            while (iss >> tok) {
                nums.push_back(tok);
            }
            if (nums.size() < 2 ||
                !isValidFloatNoExp(nums[0]) ||
                !isValidFloatNoExp(nums[1])) {
                std::cout << "LIGNE " << lineNum << " DONNEE INCOMPLETE\n";
                ++defautsCount;
                continue;
            }
            ++uvCount;
        } else if (kind == "f") {
            std::vector<std::string> rawCoins;
            std::string tok;
            while (iss >> tok) {
                std::string cleaned = trim(tok);
                if (!cleaned.empty()) rawCoins.push_back(cleaned);
            }

            std::vector<CoinParsed> parsedCoins;
            parsedCoins.reserve(rawCoins.size());
            bool coinMalformed = false;
            for (const auto& rc : rawCoins) {
                CoinParsed cp;
                if (!parseCoinToken(rc, cp)) {
                    coinMalformed = true;
                    break;
                }
                parsedCoins.push_back(cp);
            }

            if (coinMalformed) {
                std::cout << "LIGNE " << lineNum << " COIN MAL FORME\n";
                ++defautsCount;
                continue;
            }

            if (parsedCoins.size() < 3) {
                std::cout << "LIGNE " << lineNum << " FACE INCOMPLETE\n";
                ++defautsCount;
                continue;
            }

            if (parsedCoins.size() > 4) {
                std::cout << "LIGNE " << lineNum << " FACE TROP GRANDE\n";
                ++defautsCount;
                continue;
            }

            std::vector<std::tuple<long long, long long, long long>> resolvedTriplets;
            resolvedTriplets.reserve(parsedCoins.size());
            bool indexOutOfRange = false;

            for (const auto& cp : parsedCoins) {
                long long rp = 0, rt = 0, rn = 0;
                if (!resolveIndex(cp.p, posCount, rp)) {
                    indexOutOfRange = true;
                    break;
                }
                if (cp.hasT) {
                    if (!resolveIndex(cp.t, uvCount, rt)) {
                        indexOutOfRange = true;
                        break;
                    }
                }
                if (cp.hasN) {
                    if (!resolveIndex(cp.n, normCount, rn)) {
                        indexOutOfRange = true;
                        break;
                    }
                }
                resolvedTriplets.emplace_back(rp, rt, rn);
            }

            if (indexOutOfRange) {
                std::cout << "LIGNE " << lineNum << " INDEX HORS LISTE\n";
                ++defautsCount;
                continue;
            }

            for (const auto& tr : resolvedTriplets) {
                if (vertexMap.find(tr) == vertexMap.end()) {
                    long long newIdx = static_cast<long long>(vertexMap.size());
                    vertexMap[tr] = newIdx;
                    ++sommetsCount;
                }
            }

            if (parsedCoins.size() == 3) {
                trianglesCount += 1;
            } else if (parsedCoins.size() == 4) {
                trianglesCount += 2;
            }
        }
    }

    long long rapport = (posCount > 0)
        ? ((sommetsCount * 100LL) / static_cast<long long>(posCount))
        : 0LL;

    std::cout << "POSITIONS " << posCount
              << " UV " << uvCount
              << " NORMALES " << normCount << "\n";
    std::cout << "SOMMETS " << sommetsCount
              << " TRIANGLES " << trianglesCount << "\n";
    std::cout << "RAPPORT " << rapport << "\n";
    if (defautsCount == 0) {
        std::cout << "ETAT COMPLET\n";
    } else {
        std::cout << "ETAT DEFAUTS " << defautsCount << "\n";
    }

    return 0;
}