#pragma once

#include <string>
#include <vector>
#include <map>

#include "Belief.hpp"
#include "Component.hpp"

using json = nlohmann::ordered_json;

// -----------------------------------------------------------------------------
// HUD Registers
// -----------------------------------------------------------------------------
struct HudRegisters
{
    uint32_t row_count = 0;
    uint32_t active_row = 0;
    std::string last_detail;
};

struct HudRow {
    std::string left;
    std::string right;
};

// -----------------------------------------------------------------------------
// HUD Component
// -----------------------------------------------------------------------------
class Hud : public mpp::Component<Hud>
{
public:
    explicit Hud(int sba);

    json serialize_registers() const;
    void apply_snapshot(const json& j);
    void legacy_apply_snapshot(const json& j);
    void on_message(const json& j);
    void on_parse_error(const json::parse_error&) {}
    void on_unknown_parse_error() {}

    void publish_snapshot();

    void render_ascii();
    
protected:
    const char* component_name() const override { return "HUD"; }

private:
    HudRegisters regs_;
    std::vector<HudRow> rows_;
    std::vector<std::string> row_ledger_;
    std::vector<mpp::Belief> ledger_;
};
