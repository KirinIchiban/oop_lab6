#ifndef FACTORY_H
#define FACTORY_H

#include "NPC.h"
#include <memory>


class NPCTypeParser {
public:
    static NPCtype parse(const std::string& s);
};

class NPC_factory_create {
public:
    static std::shared_ptr<NPC> create_npc(const NPCtype& type, const std::string& name, unsigned int x = 0, unsigned int y = 0);
    virtual ~NPC_factory_create() = default;  
};

class NPCFactory_with_file {
public:
    static std::vector<std::shared_ptr<NPC>> load_from_file(const std::string& filename);
    virtual ~NPCFactory_with_file() = default;
};

#endif
