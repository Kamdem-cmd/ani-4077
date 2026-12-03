#include <iostream>
#include <string>
#include <vector>

struct Event {
    std::string type;
    std::string cat;
    int id = 0;
};

void simuler(const std::vector<Event>& events, bool viderSurImage, const std::string& label) {
    int reelProg = 0, cacheProg = 0, demProg = 0;
    int reelTex = 0, cacheTex = 0, demTex = 0;

    long long emises = 0;
    long long evitees = 0;
    long long faux = 0;
    long long premierFaux = -1;
    long long dessinNum = 0;

    for (const auto& ev : events) {
        if (ev.type == "IMAGE") {
            if (viderSurImage) {
                cacheProg = 0;
                cacheTex = 0;
            }
        } else if (ev.type == "LIE") {
            if (ev.cat == "PROGRAMME") {
                demProg = ev.id;
                if (cacheProg == ev.id) {
                    evitees++;
                } else {
                    emises++;
                    cacheProg = ev.id;
                    reelProg = ev.id;
                }
            } else if (ev.cat == "TEXTURE") {
                demTex = ev.id;
                if (cacheTex == ev.id) {
                    evitees++;
                } else {
                    emises++;
                    cacheTex = ev.id;
                    reelTex = ev.id;
                }
            }
        } else if (ev.type == "DEHORS") {
            if (ev.cat == "PROGRAMME") {
                reelProg = ev.id;
            } else if (ev.cat == "TEXTURE") {
                reelTex = ev.id;
            }
        } else if (ev.type == "DESSINE") {
            dessinNum++;
            if (reelProg != demProg || reelTex != demTex) {
                faux++;
                if (premierFaux == -1) {
                    premierFaux = dessinNum;
                }
            }
        }
    }

    std::cout << label << " EMISES " << emises
              << " EVITEES " << evitees
              << " FAUX " << faux;
    if (premierFaux == -1) {
        std::cout << " PREMIER AUCUN\n";
    } else {
        std::cout << " PREMIER " << premierFaux << "\n";
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<Event> events(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> events[i].type;
        if (events[i].type == "LIE" || events[i].type == "DEHORS") {
            std::cin >> events[i].cat >> events[i].id;
        }
    }

    simuler(events, true, "VIDE");
    simuler(events, false, "GARDE");

    return 0;
}