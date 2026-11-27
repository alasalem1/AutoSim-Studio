#ifndef AUTOSIM_CAN_BUS_HPP
#define AUTOSIM_CAN_BUS_HPP

#include "can_frame.hpp"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace autosim {

class CanBus {
public:
    using NodeId = std::uint32_t;

    NodeId registerNode(const std::string& name);
    void unregisterNode(NodeId node_id);

    void addFilter(
        NodeId node_id,
        std::uint16_t identifier,
        std::uint16_t mask = CanFrame::MAX_STANDARD_ID
    );

    void clearFilters(NodeId node_id);

    void transmit(NodeId sender, const CanFrame& frame);

    std::optional<CanFrame> receive(NodeId node_id);

    std::size_t pendingCount(NodeId node_id) const;
    std::size_t nodeCount() const noexcept;

private:
    struct AcceptanceFilter {
        std::uint16_t identifier;
        std::uint16_t mask;
    };

    struct Node {
        std::string name;
        std::vector<AcceptanceFilter> filters;
        std::deque<CanFrame> receive_queue;
    };

    Node& getNode(NodeId node_id);
    const Node& getNode(NodeId node_id) const;

    static bool accepts(
        const Node& node,
        std::uint16_t identifier
    );

    std::map<NodeId, Node> nodes_;
    NodeId next_node_id_ = 1;
};

} // namespace autosim

#endif
