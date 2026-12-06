#include "solver.hpp"

int find_highest_reachable_node(const std::vector<UpdateNode>& nodes, const ComponentMap& target) {
    int num_nodes = nodes.size();
    if (num_nodes == 0) return -1;

    int num_components = target.size();
    if (num_components == 0) return num_nodes - 1;

    std::vector<const std::string*> target_components(num_components);
    std::vector<const std::string*> target_versions(num_components);

    int idx = 0;
    for (const auto& kv : target) {
        target_components[idx] = &(kv.first.get());
        target_versions[idx] = &(kv.second.get());
        idx++;
    }

    auto prev_node = std::make_unique<int[]>(num_nodes * num_components);
    auto global_last_node = std::make_unique<int[]>(num_components);
    auto provided_comps = std::make_unique<int[]>(num_nodes * num_components);
    auto provided_counts = std::make_unique<int[]>(num_nodes);
    auto matches_target = std::make_unique<bool[]>(num_nodes * num_components);

    for (int c = 0; c < num_components; c++) {
        global_last_node[c] = -1;
    }

    for (int i = 0; i < num_nodes; i++) {
        provided_counts[i] = 0;
        for (int c = 0; c < num_components; c++) {
            prev_node[i * num_components + c] = -1;
            matches_target[i * num_components + c] = false;

            const std::string& comp_ref = *target_components[c];
            auto it = nodes[i].mapFromComponentNameToUpdatedVersion.find(std::cref(comp_ref));
            if (it != nodes[i].mapFromComponentNameToUpdatedVersion.end()) {
                prev_node[i * num_components + c] = global_last_node[c];
                global_last_node[c] = i;
                provided_comps[i * num_components + provided_counts[i]++] = c;
                
                const std::string* provided_version = &(it->second.get());
                matches_target[i * num_components + c] = (provided_version == target_versions[c]);
            }
        }
    }

    auto curr_node = std::make_unique<int[]>(num_components);
    auto skipped = std::make_unique<bool[]>(num_nodes);
    auto queue = std::make_unique<int[]>(num_nodes);

    for (int candidate = num_nodes - 1; candidate >= 0; candidate--) {
        for (int i = 0; i <= candidate; i++) skipped[i] = false;
        int head = 0, tail = 0;
        bool possible = true;

        for (int c = 0; c < num_components; c++) {
            int p = global_last_node[c];
            while (p > candidate) {
                p = prev_node[p * num_components + c];
            }
            curr_node[c] = p;

            if (p == -1) {
                possible = false;
                break;
            }

            if (!matches_target[p * num_components + c]) {
                if (!skipped[p]) {
                    skipped[p] = true;
                    queue[tail++] = p;
                }
            }
        }

        if (!possible) continue;

        while (head < tail) {
            int i = queue[head++];

            if (!nodes[i].isSkippable) {
                possible = false;
                break;
            }

            for (int j = 0; j < provided_counts[i]; j++) {
                int c = provided_comps[i * num_components + j];
                if (curr_node[c] == i) {
                    int p = prev_node[i * num_components + c];
                    while (p != -1 && skipped[p]) {
                        p = prev_node[p * num_components + c];
                    }
                    curr_node[c] = p;

                    if (p == -1) {
                        possible = false;
                        break;
                    }

                    if (!matches_target[p * num_components + c]) {
                        if (!skipped[p]) {
                            skipped[p] = true;
                            queue[tail++] = p;
                        }
                    }
                }
            }
            if (!possible) break;
        }

        if (possible) {
            return candidate;
        }
    }

    return -1;
}
