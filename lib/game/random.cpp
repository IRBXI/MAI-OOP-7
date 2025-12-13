#include "random.hpp"

#include "map.hpp"
#include "npc_factory.hpp"
#include <random>

namespace game {

RandomUniformInt::RandomUniformInt(int start, int end,
                                   std::pair<bool, int> with_seed) noexcept
    : distrib_(start, end) {
    if (with_seed.first) {
        gen_ = std::mt19937(with_seed.second);
    } else {
        gen_ = std::mt19937(rd_());
    }
}

int RandomUniformInt::operator()() noexcept { return distrib_(gen_); }

Dice::Dice(std::pair<bool, int> with_seed) noexcept
    : distrib_(1, 6, with_seed) {};

int Dice::Roll() noexcept { return distrib_(); }

NPCVariant GetRandomNPC() noexcept {
    static std::vector<std::string> random_names = {
        "Addilyn Chang",   "Ari Diaz",          "Elena Burke",
        "Jax Stanton",     "Jaycee Baxter",     "Tomas McGuire",
        "April Salinas",   "Edgar Michael",     "Aubriella Powell",
        "Bennett Coleman", "Julia Reynolds",    "Vincent Navarro",
        "Winter Velez",    "Kareem Martin",     "Mila Roman",
        "Kian Bauer",      "Haley Kelly",       "Cooper Hodge",
        "Coraline Craig",  "Odin Bryan",        "Meredith Guzman",
        "Jude Jarvis",     "Elisabeth Blevins", "Avi Mata",
        "Lillie Medina",   "George Stein",      "Leilany Taylor",
        "Jackson Peralta", "Malayah Sweeney",   "Nixon Espinoza",
        "Lucille Page",    "Pablo Donovan",     "Azariah Brady",
        "Reed Freeman",    "Norah Mathis",      "Gustavo Allen",
        "Riley Hayden",    "Leroy Moon",        "Naya Johnson",
        "Noah Cardenas",   "Raven Porter",      "Rhett Hutchinson",
        "Jamie Wall",      "Issac Stanley",     "Gracelyn Rowland",
        "Eliezer Barton",  "Danna Estrada",     "Phoenix Eaton",
        "Miley Abbott",    "Kohen Avery"};
    RandomUniformInt npc_type_generator(0, 2);
    RandomUniformInt coords_generator(0, MAP_SIZE - 1);
    RandomUniformInt name_generator(0, 49);
    NPCEnum npc_type = static_cast<NPCEnum>(npc_type_generator());
    int x = coords_generator();
    int y = coords_generator();
    return NPCFactory::CreateNPC(npc_type, random_names[name_generator()],
                                 {x, y});
};

} // namespace game
