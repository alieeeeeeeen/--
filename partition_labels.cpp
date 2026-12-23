#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<int> partitionLabels(std::string s) {
        // last[c] = last index of letter c in s
        std::vector<int> last(26, -1);
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            last[s[i] - 'a'] = i;
        }

        std::vector<int> parts;
        int start = 0;
        int end = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            // A partition must cover every letter that appears inside it,
            // so the right edge is the farthest last occurrence seen so far.
            end = std::max(end, last[s[i] - 'a']);
            if (i == end) {
                parts.push_back(end - start + 1);
                start = i + 1;
            }
        }
        return parts;
    }
};

namespace {

void expectEqual(const std::string& name, const std::vector<int>& got,
                 const std::vector<int>& want) {
    if (got != want) {
        std::cerr << "FAIL " << name << "\n  got:  [";
        for (size_t i = 0; i < got.size(); ++i) {
            if (i) std::cerr << ",";
            std::cerr << got[i];
        }
        std::cerr << "]\n  want: [";
        for (size_t i = 0; i < want.size(); ++i) {
            if (i) std::cerr << ",";
            std::cerr << want[i];
        }
        std::cerr << "]\n";
        std::exit(1);
    }
    std::cout << "PASS " << name << "\n";
}

}  // namespace

int main() {
    Solution sol;

    expectEqual("example1",
                sol.partitionLabels("ababcbacadefegdehijhklij"),
                {9, 7, 8});
    expectEqual("example2",
                sol.partitionLabels("eccbbbbdec"),
                {10});
    expectEqual("single",
                sol.partitionLabels("a"),
                {1});
    expectEqual("all-distinct",
                sol.partitionLabels("abcdef"),
                {1, 1, 1, 1, 1, 1});
    expectEqual("all-same",
                sol.partitionLabels("aaaaaa"),
                {6});
    expectEqual("two-groups",
                sol.partitionLabels("ababcc"),
                {4, 2});
    expectEqual("nested-ranges",
                sol.partitionLabels("abaccbdeffed"),
                {6, 6});
    expectEqual("max-length-500",
                sol.partitionLabels(std::string(500, 'z')),
                {500});

    std::cout << "All tests passed.\n";
    return 0;
}
