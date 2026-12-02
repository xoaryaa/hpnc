#include "test.hpp"
#include "hpnc/mmio.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

static const char* kHeader = "%%MatrixMarket matrix coordinate real general\n";

TEST(mmio_writes_coordinate_format) {
    // [2 -1 0; 0 0 0; 0.5 0 3], with an empty middle row
    const hpnc::CsrMatrix A{3, 3, {0, 2, 2, 4}, {0, 1, 0, 2}, {2, -1, 0.5, 3}};
    std::ostringstream os;
    hpnc::write_matrix_market(os, A);
    CHECK(os.str() == std::string(kHeader) + "3 3 4\n1 1 2\n1 2 -1\n3 1 0.5\n3 3 3\n");
}

TEST(mmio_values_round_trip_exactly) {
    const std::vector<double> v{0.1, -1.0 / 3.0, 6.02214076e23, 4.9e-324};
    const hpnc::CsrMatrix A{1, 4, {0, 4}, {0, 1, 2, 3}, v};
    std::ostringstream os;
    hpnc::write_matrix_market(os, A);
    std::istringstream is(os.str());
    std::string line;
    std::getline(is, line);
    std::getline(is, line);
    for (int k = 0, i, j; k < 4; ++k) {
        double x;
        is >> i >> j >> x;
        CHECK(i == 1 && j == k + 1 && x == v[k]);
    }
}

TEST(mmio_file_output_and_errors) {
    const hpnc::CsrMatrix A{2, 2, {0, 1, 2}, {1, 0}, {1.5, -2}};
    const auto path = std::filesystem::temp_directory_path() / "hpnc_test_mmio.mtx";
    hpnc::write_matrix_market(path.string(), A);
    std::stringstream got;
    got << std::ifstream(path).rdbuf();
    std::filesystem::remove(path);
    CHECK(got.str() == std::string(kHeader) + "2 2 2\n1 2 1.5\n2 1 -2\n");

    bool threw = false;
    try { hpnc::write_matrix_market("/nonexistent-dir/x.mtx", A); }
    catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);

    hpnc::CsrMatrix bad = A;
    bad.col_idx[0] = 5;
    threw = false;
    std::ostringstream os;
    try { hpnc::write_matrix_market(os, bad); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw && os.str().empty());
}
