#ifndef SIMULATION_H
#define SIMULATION_H

#include <QList>
#include <QMap>
#include <QPointer>

#include "../resources/resource.h"
#include "../graphics/mindmapnode.h"

class Simulation
{
public:
    void addInstallation(MindMapNode *node);

    double calculateProduction(ResourceType type) const;
    double calculateConsumption(ResourceType type) const;
    double calculateBalance(ResourceType type) const;

    QMap<ResourceType,double> stocks;
    int day = 0;
    QString advanceDay();
private:
    QList<QPointer<MindMapNode>> m_installations;
};

#endif