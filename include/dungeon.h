#pragma once
#include "NPC.h"
#include "factory.h"
#include "observer.h"
#include "visitor.h"
#include <vector>
#include <memory>
#include <string>

class Dungeon {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::shared_ptr<ObserverManager> observerManager;

public:
    Dungeon() : observerManager(std::make_shared<ObserverManager>()) {}
    void addObserver(std::shared_ptr<Observer> obs) { observerManager->addObserver(obs); }
    void addNPC(const NPCtype& type, const std::string& name, unsigned int x = 0, unsigned int y = 0);
    void print() const;
    void battle(double distance);
    void load(const std::string& filename);
    void save(const std::string& filename);
};
