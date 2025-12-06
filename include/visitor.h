#ifndef VISITOR_H
#define VISITOR_H

#include "observer.h"
#include <memory>

class NPC;
class Elf;
class Knight;
class Druid;
class BattleProcessor;  
class BattleNotifier;   
class ObserverManager;  
class BattleProcessor;   
class BattleNotifier;       
class ObserverManager;   
class NPC;              

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Elf& elf) = 0;
    virtual void visit(Knight& knight) = 0;
    virtual void visit(Druid& druid) = 0;
};

class BattleNotifier {
private:
    std::shared_ptr<ObserverManager> observerManager;

public:
    explicit BattleNotifier(std::shared_ptr<ObserverManager> mgr) : observerManager(mgr) {}
    void notify(NPC& attacker, NPC& defender, bool attackerDies, bool defenderDies);
};

class BattleProcessor {
private:
    BattleNotifier& notifier;

public:
    explicit BattleProcessor(BattleNotifier& notifier) : notifier(notifier) {}
    void processResult(NPC& attacker, NPC& defender, bool attackerDies, bool defenderDies);
};

class BattleVisitor : public Visitor {
private:
    BattleProcessor& proc;
    double battleRange;
    NPC* currentTarget;
    
public:
    BattleVisitor(BattleProcessor& processor, double range) : proc(processor), battleRange(range), currentTarget(nullptr) {}
    void visit(Knight& knight) override;
    void visit(Druid& druid) override;
    void visit(Elf& elf) override;
    bool canFight(NPC& attacker, NPC& defender) const;
    
    void set_target(NPC* target) { currentTarget = target; }
    void fight(NPC& attacker, NPC& defender);
    void runBattles(std::vector<std::shared_ptr<NPC>>& npcs);
    ~BattleVisitor() override = default;
};


#endif