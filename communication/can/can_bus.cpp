#include "can_bus.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

namespace autosim {

CanBus::NodeId CanBus::registerNode(const std::string& name)
{
    if (name.empty()) {
        throw std::invalid_argument(
            "CAN node name cannot be empty"
        );
    }

    if (next_node_id_ == 0) {
        throw std::overflow_error(
            "CAN node identifier space exhausted"
        );
    }

    const NodeId node_id = next_node_id_++;

    nodes_.emplace(
        node_id,
        Node{name, {}, {}}
    );

    return node_id;
}

void CanBus::unregisterNode(NodeId node_id)
{
    const auto it = nodes_.find(node_id);

    if (it == nodes_.end()) {
        throw std::out_of_range("CAN node does not exist");
    }

    nodes_.erase(it);
}

CanBus::Node& CanBus::getNode(NodeId node_id)
{
    const auto it = nodes_.find(node_id);

    if (it == nodes_.end()) {
        throw std::out_of_range("CAN node does not exist");
    }

    return it->second;
}

const CanBus::Node& CanBus::getNode(NodeId node_id) const
{
    const auto it = nodes_.find(node_id);

    if (it == nodes_.end()) {
        throw std::out_of_range("CAN node does not exist");
    }

    return it->second;
}

void CanBus::addFilter(
    NodeId node_id,
    std::uint16_t identifier,
    std::uint16_t mask
)
{
    if (identifier > CanFrame::MAX_STANDARD_ID ||
        mask > CanFrame::MAX_STANDARD_ID) {
        throw std::invalid_argument(
            "CAN filter identifier and mask must be 11-bit values"
        );
    }

    Node& node = getNode(node_id);

    node.filters.push_back({identifier, mask});
}

void CanBus::clearFilters(NodeId node_id)
{
    getNode(node_id).filters.clear();
}

bool CanBus::accepts(
    const Node& node,
    std::uint16_t identifier
)
{
    // No filters means accept every standard CAN identifier.
    if (node.filters.empty()) {
        return true;
    }

    for (const auto& filter : node.filters) {
        if ((identifier & filter.mask) ==
            (filter.identifier & filter.mask)) {
            return true;
        }
    }

    return false;
}

void CanBus::transmit(NodeId sender, const CanFrame& frame)
{
    // Ensure the sender is registered.
    getNode(sender);

    // Deliver a copy to every other node that accepts the identifier.
    for (auto& entry : nodes_) {
        const NodeId receiver_id = entry.first;
        Node& receiver = entry.second;

        // No local loopback in this implementation.
        if (receiver_id == sender) {
            continue;
        }

        if (accepts(receiver, frame.identifier())) {
            receiver.receive_queue.push_back(frame);
        }
    }
}

std::optional<CanFrame> CanBus::receive(NodeId node_id)
{
    Node& node = getNode(node_id);

    if (node.receive_queue.empty()) {
        return std::nullopt;
    }

    CanFrame frame = node.receive_queue.front();
    node.receive_queue.pop_front();

    return frame;
}

std::size_t CanBus::pendingCount(NodeId node_id) const
{
    return getNode(node_id).receive_queue.size();
}

std::size_t CanBus::nodeCount() const noexcept
{
    return nodes_.size();
}

} // namespace autosim
