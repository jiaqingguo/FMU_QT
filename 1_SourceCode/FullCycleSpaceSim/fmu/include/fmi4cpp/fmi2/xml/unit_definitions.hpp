#ifndef FMI4CPP_UNITDEFINITIONS_HPP
#define FMI4CPP_UNITDEFINITIONS_HPP
#include <optional>
#include <string>
#include <vector>
namespace fmi4cpp::fmi2 { struct base_unit { std::optional<int> kg = 0; std::optional<int> m = 0; std::optional<int> s = 0; std::optional<int> A = 0; std::optional<int> K = 0; std::optional<int> mol = 0; std::optional<int> cd = 0; std::optional<int> rad = 0; std::optional<double> factor = 1.0; std::optional<double> offset = 0.0; }; struct display_unit { std::string name; double factor = 1.0; double offset = 0.0; }; struct unit { std::string name; base_unit base_unit; std::vector<display_unit> display_units; }; struct unit_definitions { std::vector<unit> units; }; }
#endif
