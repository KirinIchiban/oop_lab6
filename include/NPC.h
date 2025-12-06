#pragma once
#include <string>
#include <memory>
#include <vector>
#include "point.h"

class Visitor;
enum class NPCtype;

enum class NPCtype {
    Elf,
    Druid,
    Knight
};

class NPC {
    friend std::ostream& operator<<(std::ostream& os, const NPC& np);
public:
    NPC(const std::string& name, NPCtype voin, unsigned int x, unsigned int y) : p(x, y), name(name), type(voin), alive(true) {}
    
    virtual ~NPC() = default;
    virtual std::string getTypeStr() const = 0;
    virtual void accept(Visitor& v) = 0;

    unsigned int getX() const { return p.get_x(); }
    unsigned int getY() const { return p.get_y(); }
    Point get_coord() const { return p; }
    std::string getName() const { return name; }
    NPCtype getType() const { return type; }
    bool isAlive() const { return alive; }
    void mark_dead() { alive = false; }
    double distanceTo(const NPC& other) const;

protected:
    Point p;
    std::string name;
    NPCtype type;
    bool alive;
};

inline std::ostream& operator<<(std::ostream& os, const NPC& npc) {
    return os << npc.getTypeStr();
}

class Elf : public NPC {
public:
    Elf(const std::string& name, unsigned int x, unsigned int y) : NPC(name, NPCtype::Elf, x, y) {}
    std::string getTypeStr() const override;
    void accept(Visitor& v) override;
};

class Druid : public NPC {
public:
    Druid(const std::string& name, unsigned int x, unsigned int y) : NPC(name, NPCtype::Druid, x, y) {}
    std::string getTypeStr() const override;
    void accept(Visitor& v) override;
};

class Knight : public NPC {
public:
    Knight(const std::string& name, unsigned int x, unsigned int y) : NPC(name, NPCtype::Knight, x, y) {}
    std::string getTypeStr() const override;
    void accept(Visitor& v) override;
};