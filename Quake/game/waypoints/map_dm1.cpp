// map_dm1.cpp -- the game code of QuakeC's waypoints/map_dm1.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int map_dm1 = 9648;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm1.qc:9
void map_dm1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm1);
	qc::make_way (glm::vec3 (640.0f, 716.0f, 46.0f), glm::vec3 (2.0f, 20.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1066.0f, 733.0f, 94.0f), glm::vec3 (1.0f, 3.0f, 40.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1054.0f, 1321.0f, 94.0f), glm::vec3 (2.0f, 4.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (783.0f, 1313.0f, 46.0f), glm::vec3 (6.0f, 37.0f, 3.0f), 5.0f, 0.0f);
	qc::make_way (glm::vec3 (585.0f, 883.0f, 46.0f), glm::vec3 (4.0f, 6.0f, 37.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (901.0f, 1060.0f, 46.0f), glm::vec3 (4.0f, 5.0f, 37.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (448.0f, 1313.0f, 42.0f), glm::vec3 (37.0f, 27.0f, 8.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (436.0f, 1562.0f, 46.0f), glm::vec3 (7.0f, 9.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (238.0f, 1593.0f, 46.0f), glm::vec3 (8.0f, 10.0f, 44.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-122.0f, 1583.0f, -98.0f), glm::vec3 (9.0f, 11.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-127.0f, 1414.0f, -98.0f), glm::vec3 (10.0f, 12.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (113.0f, 1416.0f, -98.0f), glm::vec3 (11.0f, 13.0f, 43.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (109.0f, 1287.0f, -98.0f), glm::vec3 (12.0f, 14.0f, 41.0f), 31.0f, 0.0f);
	qc::make_way (glm::vec3 (417.0f, 1258.0f, -98.0f), glm::vec3 (13.0f, 35.0f, 31.0f), 15.0f, 0.0f);
	qc::make_way (glm::vec3 (157.0f, 916.0f, -98.0f), glm::vec3 (46.0f, 16.0f, 31.0f), 14.0f, 0.0f);
	qc::make_way (glm::vec3 (-292.0f, 866.0f, -98.0f), glm::vec3 (46.0f, 38.0f, 41.0f), 15.0f, 0.0f);
	qc::make_way (glm::vec3 (397.0f, 1595.0f, -98.0f), glm::vec3 (35.0f, 7.0f, 0.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (-143.0f, 1418.0f, 46.0f), glm::vec3 (44.0f, 19.0f, 0.0f), 0.0f, 32784.0f);
	qc::make_way (glm::vec3 (-385.0f, 1407.0f, 46.0f), glm::vec3 (36.0f, 18.0f, 0.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (607.0f, 608.0f, 46.0f), glm::vec3 (1.0f, 51.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (77.0f, 614.0f, 46.0f), glm::vec3 (51.0f, 48.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-501.0f, 770.0f, 46.0f), glm::vec3 (47.0f, 23.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-534.0f, 988.0f, 46.0f), glm::vec3 (22.0f, 24.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-655.0f, 992.0f, 46.0f), glm::vec3 (23.0f, 25.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-651.0f, 1227.0f, 46.0f), glm::vec3 (24.0f, 26.0f, 32.0f), 45.0f, 0.0f);
	qc::make_way (glm::vec3 (-524.0f, 1592.0f, 46.0f), glm::vec3 (25.0f, 10.0f, 39.0f), 45.0f, 128.0f);
	qc::make_way (glm::vec3 (443.0f, 1145.0f, 46.0f), glm::vec3 (7.0f, 28.0f, 29.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (220.0f, 1236.0f, 46.0f), glm::vec3 (27.0f, 30.0f, 31.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (178.0f, 1027.0f, 46.0f), glm::vec3 (27.0f, 30.0f, 31.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (28.0f, 1157.0f, 46.0f), glm::vec3 (29.0f, 28.0f, 31.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (153.0f, 1154.0f, -98.0f), glm::vec3 (13.0f, 15.0f, 41.0f), 14.0f, 0.0f);
	qc::make_way (glm::vec3 (-307.0f, 1219.0f, 94.0f), glm::vec3 (25.0f, 33.0f, 39.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-292.0f, 1100.0f, 94.0f), glm::vec3 (32.0f, 16.0f, 38.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (464.0f, 823.0f, 46.0f), glm::vec3 (52.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (435.0f, 1451.0f, -98.0f), glm::vec3 (17.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-300.0f, 1432.0f, 46.0f), glm::vec3 (10.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (600.0f, 1309.0f, 46.0f), glm::vec3 (4.0f, 5.0f, 7.0f), 6.0f, 0.0f);
	qc::make_way (glm::vec3 (-322.0f, 1007.0f, -98.0f), glm::vec3 (16.0f, 41.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-543.0f, 1222.0f, 46.0f), glm::vec3 (26.0f, 32.0f, 45.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1000.0f, 941.0f, 94.0f), glm::vec3 (6.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-156.0f, 1049.0f, -98.0f), glm::vec3 (38.0f, 31.0f, 16.0f), 13.0f, 0.0f);
	qc::make_way (glm::vec3 (104.0f, 1392.0f, 46.0f), glm::vec3 (44.0f, 11.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (280.0f, 1416.0f, -98.0f), glm::vec3 (12.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (280.0f, 1416.0f, 46.0f), glm::vec3 (18.0f, 9.0f, 42.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-656.0f, 1417.0f, 46.0f), glm::vec3 (25.0f, 26.0f, 39.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-263.0f, 723.0f, -98.0f), glm::vec3 (15.0f, 16.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-203.0f, 769.0f, 46.0f), glm::vec3 (48.0f, 22.0f, 38.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (82.0f, 763.0f, 46.0f), glm::vec3 (21.0f, 47.0f, 50.0f), 15.0f, 0.0f);
	qc::make_way (glm::vec3 (348.0f, 758.0f, 46.0f), glm::vec3 (34.0f, 0.0f, 0.0f), 0.0f, 256.0f);
	qc::make_way (glm::vec3 (141.0f, 764.0f, 46.0f), glm::vec3 (49.0f, 0.0f, 0.0f), 0.0f, 256.0f);
	qc::make_way (glm::vec3 (488.0f, 607.0f, 46.0f), glm::vec3 (52.0f, 20.0f, 21.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (482.0f, 683.0f, 54.0f), glm::vec3 (51.0f, 34.0f, 0.0f), 0.0f, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
