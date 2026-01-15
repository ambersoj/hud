#include "Hud.hpp"
#include <iostream>

// -----------------------------------------------------------------------------
// Construction
// -----------------------------------------------------------------------------
Hud::Hud(int sba)
    : mpp::Component<Hud>(sba, /*publish_period_ms=*/ 0, /*listen_bus=*/false)
{
}


// -----------------------------------------------------------------------------
// Serialization
// -----------------------------------------------------------------------------
json Hud::serialize_registers() const
{
    json j;
    j["component"] = "HUD";
    j["row_count"] = regs_.row_count;
    j["active_row"] = regs_.active_row;
    j["last_detail"] = regs_.last_detail;
    return j;
}

void Hud::publish_snapshot()
{
}

// -----------------------------------------------------------------------------
// Snapshot ingestion (ignored except for identity)
// -----------------------------------------------------------------------------
void Hud::apply_snapshot(const json& j)
{
    if (j.contains("verb")) {
        const std::string verb = j["verb"];

        if (verb == "GET") {
            reply_json(serialize_registers());
            return;
        }

        if (verb == "PUT") {
            if (j.value("resource", "") == "rows" && j.contains("body")) {
                rows_.clear();
                for (const auto& r : j["body"]) {
                    rows_.push_back({
                        r.value("left", ""),
                        r.value("right", "")
                    });
                }
                regs_.row_count = rows_.size();
            }
            return;
        }

        if (verb == "POST") {
            if (j.value("action", "") == "render") {
                render_ascii();
            }
            return;
        }
    }
    legacy_apply_snapshot(j);
}

void Hud::legacy_apply_snapshot(const json& j)
{
    if (j.value("component", "") != "BLS")
        return;

    if (!j.contains("beliefs"))
        return;

    ledger_.clear();

    for (const auto& b : j["beliefs"]) {
        ledger_.push_back(mpp::Belief{
            b.value("component", ""),
            b.value("subject", ""),
            b.value("polarity", false),
            b.value("context", json::object())
        });
    }

    render_ascii();
}

// -----------------------------------------------------------------------------
// Belief ingestion (ledger)
// -----------------------------------------------------------------------------
void Hud::on_message(const json&)
{
    // HUD never ingests beliefs directly
}


// -----------------------------------------------------------------------------
// Rendering
// -----------------------------------------------------------------------------
void Hud::render_ascii()
{
    std::cout << "\033[2J\033[H";

    for (const auto& r : rows_) {
        std::cout
            << "| "
            << r.left
            << " | "
            << r.right
            << "\n";
    }

    regs_.last_detail = std::to_string(rows_.size()) + " rows";
    std::cout.flush();
}
