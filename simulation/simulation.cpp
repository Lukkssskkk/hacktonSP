#include "simulation.h"

void Simulation::addInstallation(MindMapNode *node)
{
    if (node && !m_installations.contains(QPointer<MindMapNode>(node)))
        m_installations.append(QPointer<MindMapNode>(node));
}

double Simulation::calculateProduction(ResourceType type) const
{
    double total = 0;

    for (const auto &node : m_installations)
    {
        if (!node) continue;
        for (const Resource &resource : node->production())
        {
            if (resource.type == type)
                total += resource.amount;
        }
    }

    return total;
}

double Simulation::calculateConsumption(ResourceType type) const
{
    double total = 0;

    for (const auto &node : m_installations)
    {
        if (!node) continue;
        for (const Resource &resource : node->consumption())
        {
            if (resource.type == type)
                total += resource.amount;
        }
    }

    return total;
}

double Simulation::calculateBalance(ResourceType type) const
{
    return calculateProduction(type) -
           calculateConsumption(type);
}
QString Simulation::advanceDay(){
    QString report;
    QMap<ResourceType,double> produced;
    for(const auto &node : m_installations){
        if(!node) continue;
        QMap<ResourceType,double> demand;
        for(const auto &r:node->consumption()) demand[r.type]+=r.amount;
        double fraction=1;
        for(auto it=demand.cbegin();it!=demand.cend();++it)
            if(it.value()>0) fraction=qMin(fraction,stocks.value(it.key())/it.value());
        for(auto it=demand.cbegin();it!=demand.cend();++it) stocks[it.key()]-=it.value()*fraction;
        for(const auto &r:node->production()) produced[r.type]+=r.amount*fraction;
        report+=node->title()+QString(": %1% de operação\n").arg(fraction*100,0,'f',1);
    }
    for(auto it=produced.cbegin();it!=produced.cend();++it) stocks[it.key()]+=it.value();
    return QString("Dia %1\n").arg(++day)+report;
}
