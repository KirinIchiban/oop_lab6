#ifndef OBSERVER_H
#define OBSERVER_H
#include <string>
#include <memory>
#include <vector>


class NPC;
class Observer {
public:
    virtual ~Observer() = default;
    virtual void notify(const std::string& message) = 0;
};

class FileObserver : public Observer {
public:
    explicit FileObserver(const std::string& filename = "log.txt");
    void notify(const std::string& message) override;
    ~FileObserver() override = default;
private:
    std::string filename;
};

class ConsoleObserver : public Observer {
public:
    ConsoleObserver() = default;
    void notify(const std::string& message);
    ~ConsoleObserver() override = default;
};

class ObserverManager {
private:
    std::vector<std::shared_ptr<Observer>> observers;
    
public:
    void addObserver(std::shared_ptr<Observer> observer);
    void notify(const std::string& message);
};

class BattleMessageFormatter {
public:
    static std::string formatFight(
        const NPC& attacker,
        const NPC& defender,
        bool defenderDies,
        bool attackerDies
    );
};

#endif 
