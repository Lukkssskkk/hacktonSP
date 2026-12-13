#ifndef RESOURCE_H
#define RESOURCE_H

enum class ResourceType
{
    Energy,
    Water,

    OrganicWaste,

    Worms,
    Mealworms,
    Fish,

    Vegetables,
    Fungi
};

struct Resource
{
    ResourceType type;
    double amount;
};

#include <QString>
inline QString resourceName(ResourceType t) {
    switch(t) {
    case ResourceType::Energy: return "Energia";
    case ResourceType::Water: return "Água";
    case ResourceType::OrganicWaste: return "Restos orgânicos";
    case ResourceType::Worms: return "Minhocas";
    case ResourceType::Mealworms: return "Tenébrios";
    case ResourceType::Fish: return "Peixes";
    case ResourceType::Vegetables: return "Vegetais";
    case ResourceType::Fungi: return "Fungos";
    }
    return {};
}
inline QString resourceUnit(ResourceType t) {
    return t == ResourceType::Energy ? "kWh/dia" : t == ResourceType::Water ? "L/dia" : "kg/dia";
}
#endif