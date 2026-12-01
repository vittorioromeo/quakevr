// map_dm1.cpp -- the game code of QuakeC's waypoints/map_dm1.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	// make_way('640.0 716.0  46.0', '2 20 0', 0, 0);
	qc::make_way (glm::vec3 (640.0f, 716.0f, 46.0f), glm::vec3 (2.0f, 20.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1066.0 733.0  94.0', '1 3 40', 0, 0);
	qc::make_way (glm::vec3 (1066.0f, 733.0f, 94.0f), glm::vec3 (1.0f, 3.0f, 40.0f), 0.0f, 0.0f);
	// make_way('1054.0 1321.0  94.0', '2 4 0', 0, 0);
	qc::make_way (glm::vec3 (1054.0f, 1321.0f, 94.0f), glm::vec3 (2.0f, 4.0f, 0.0f), 0.0f, 0.0f);
	// make_way('783.0 1313.0  46.0', '6 37 3', 5, 0);
	qc::make_way (glm::vec3 (783.0f, 1313.0f, 46.0f), glm::vec3 (6.0f, 37.0f, 3.0f), 5.0f, 0.0f);
	// make_way('585.0 883.0  46.0', '4 6 37', 0, 0);
	qc::make_way (glm::vec3 (585.0f, 883.0f, 46.0f), glm::vec3 (4.0f, 6.0f, 37.0f), 0.0f, 0.0f);
	// make_way('901.0 1060.0  46.0', '4 5 37', 0, 0);
	qc::make_way (glm::vec3 (901.0f, 1060.0f, 46.0f), glm::vec3 (4.0f, 5.0f, 37.0f), 0.0f, 0.0f);
	// make_way('448.0 1313.0  42.0', '37 27 8', 0, 0);
	qc::make_way (glm::vec3 (448.0f, 1313.0f, 42.0f), glm::vec3 (37.0f, 27.0f, 8.0f), 0.0f, 0.0f);
	// make_way('436.0 1562.0  46.0', '7 9 0', 0, 0);
	qc::make_way (glm::vec3 (436.0f, 1562.0f, 46.0f), glm::vec3 (7.0f, 9.0f, 0.0f), 0.0f, 0.0f);
	// make_way('238.0 1593.0  46.0', '8 10 44', 0, 0);
	qc::make_way (glm::vec3 (238.0f, 1593.0f, 46.0f), glm::vec3 (8.0f, 10.0f, 44.0f), 0.0f, 0.0f);
	// make_way('-122.0 1583.0 -98.0', '9 11 0', 0, 0);
	qc::make_way (glm::vec3 (-122.0f, 1583.0f, -98.0f), glm::vec3 (9.0f, 11.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-127.0 1414.0 -98.0', '10 12 0', 0, 0);
	qc::make_way (glm::vec3 (-127.0f, 1414.0f, -98.0f), glm::vec3 (10.0f, 12.0f, 0.0f), 0.0f, 0.0f);
	// make_way('113.0 1416.0 -98.0', '11 13 43', 0, 0);
	qc::make_way (glm::vec3 (113.0f, 1416.0f, -98.0f), glm::vec3 (11.0f, 13.0f, 43.0f), 0.0f, 0.0f);
	// make_way('109.0 1287.0 -98.0', '12 14 41', 31, 0);
	qc::make_way (glm::vec3 (109.0f, 1287.0f, -98.0f), glm::vec3 (12.0f, 14.0f, 41.0f), 31.0f, 0.0f);
	// make_way('417.0 1258.0 -98.0', '13 35 31', 15, 0);
	qc::make_way (glm::vec3 (417.0f, 1258.0f, -98.0f), glm::vec3 (13.0f, 35.0f, 31.0f), 15.0f, 0.0f);
	// make_way('157.0 916.0 -98.0', '46 16 31', 14, 0);
	qc::make_way (glm::vec3 (157.0f, 916.0f, -98.0f), glm::vec3 (46.0f, 16.0f, 31.0f), 14.0f, 0.0f);
	// make_way('-292.0 866.0 -98.0', '46 38 41', 15, 0);
	qc::make_way (glm::vec3 (-292.0f, 866.0f, -98.0f), glm::vec3 (46.0f, 38.0f, 41.0f), 15.0f, 0.0f);
	// make_way('397.0 1595.0 -98.0', '35 7 0', 0, 2);
	qc::make_way (glm::vec3 (397.0f, 1595.0f, -98.0f), glm::vec3 (35.0f, 7.0f, 0.0f), 0.0f, 2.0f);
	// make_way('-143.0 1418.0  46.0', '44 19 0', 0, 32784);
	qc::make_way (glm::vec3 (-143.0f, 1418.0f, 46.0f), glm::vec3 (44.0f, 19.0f, 0.0f), 0.0f, 32784.0f);
	// make_way('-385.0 1407.0  46.0', '36 18 0', 0, 65536);
	qc::make_way (glm::vec3 (-385.0f, 1407.0f, 46.0f), glm::vec3 (36.0f, 18.0f, 0.0f), 0.0f, 65536.0f);
	// make_way('607.0 608.0  46.0', '1 51 0', 0, 0);
	qc::make_way (glm::vec3 (607.0f, 608.0f, 46.0f), glm::vec3 (1.0f, 51.0f, 0.0f), 0.0f, 0.0f);
	// make_way(' 77.0 614.0  46.0', '51 48 0', 0, 0);
	qc::make_way (glm::vec3 (77.0f, 614.0f, 46.0f), glm::vec3 (51.0f, 48.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-501.0 770.0  46.0', '47 23 0', 0, 0);
	qc::make_way (glm::vec3 (-501.0f, 770.0f, 46.0f), glm::vec3 (47.0f, 23.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-534.0 988.0  46.0', '22 24 0', 0, 0);
	qc::make_way (glm::vec3 (-534.0f, 988.0f, 46.0f), glm::vec3 (22.0f, 24.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-655.0 992.0  46.0', '23 25 0', 0, 0);
	qc::make_way (glm::vec3 (-655.0f, 992.0f, 46.0f), glm::vec3 (23.0f, 25.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-651.0 1227.0  46.0', '24 26 32', 45, 0);
	qc::make_way (glm::vec3 (-651.0f, 1227.0f, 46.0f), glm::vec3 (24.0f, 26.0f, 32.0f), 45.0f, 0.0f);
	// make_way('-524.0 1592.0  46.0', '25 10 39', 45, 128);
	qc::make_way (glm::vec3 (-524.0f, 1592.0f, 46.0f), glm::vec3 (25.0f, 10.0f, 39.0f), 45.0f, 128.0f);
	// make_way('443.0 1145.0  46.0', '7 28 29', 0, 0);
	qc::make_way (glm::vec3 (443.0f, 1145.0f, 46.0f), glm::vec3 (7.0f, 28.0f, 29.0f), 0.0f, 0.0f);
	// make_way('220.0 1236.0  46.0', '27 30 31', 0, 0);
	qc::make_way (glm::vec3 (220.0f, 1236.0f, 46.0f), glm::vec3 (27.0f, 30.0f, 31.0f), 0.0f, 0.0f);
	// make_way('178.0 1027.0  46.0', '27 30 31', 0, 0);
	qc::make_way (glm::vec3 (178.0f, 1027.0f, 46.0f), glm::vec3 (27.0f, 30.0f, 31.0f), 0.0f, 0.0f);
	// make_way(' 28.0 1157.0  46.0', '29 28 31', 0, 128);
	qc::make_way (glm::vec3 (28.0f, 1157.0f, 46.0f), glm::vec3 (29.0f, 28.0f, 31.0f), 0.0f, 128.0f);
	// make_way('153.0 1154.0 -98.0', '13 15 41', 14, 0);
	qc::make_way (glm::vec3 (153.0f, 1154.0f, -98.0f), glm::vec3 (13.0f, 15.0f, 41.0f), 14.0f, 0.0f);
	// make_way('-307.0 1219.0  94.0', '25 33 39', 0, 0);
	qc::make_way (glm::vec3 (-307.0f, 1219.0f, 94.0f), glm::vec3 (25.0f, 33.0f, 39.0f), 0.0f, 0.0f);
	// make_way('-292.0 1100.0  94.0', '32 16 38', 0, 0);
	qc::make_way (glm::vec3 (-292.0f, 1100.0f, 94.0f), glm::vec3 (32.0f, 16.0f, 38.0f), 0.0f, 0.0f);
	// make_way('464.0 823.0  46.0', '52 0 0', 0, 128);
	qc::make_way (glm::vec3 (464.0f, 823.0f, 46.0f), glm::vec3 (52.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	// make_way('435.0 1451.0 -98.0', '17 0 0', 0, 128);
	qc::make_way (glm::vec3 (435.0f, 1451.0f, -98.0f), glm::vec3 (17.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	// make_way('-300.0 1432.0  46.0', '10 0 0', 0, 128);
	qc::make_way (glm::vec3 (-300.0f, 1432.0f, 46.0f), glm::vec3 (10.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	// make_way('600.0 1309.0  46.0', '4 5 7', 6, 0);
	qc::make_way (glm::vec3 (600.0f, 1309.0f, 46.0f), glm::vec3 (4.0f, 5.0f, 7.0f), 6.0f, 0.0f);
	// make_way('-322.0 1007.0 -98.0', '16 41 0', 0, 0);
	qc::make_way (glm::vec3 (-322.0f, 1007.0f, -98.0f), glm::vec3 (16.0f, 41.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-543.0 1222.0  46.0', '26 32 45', 0, 0);
	qc::make_way (glm::vec3 (-543.0f, 1222.0f, 46.0f), glm::vec3 (26.0f, 32.0f, 45.0f), 0.0f, 0.0f);
	// make_way('1000.0 941.0  94.0', '6 0 0', 0, 0);
	qc::make_way (glm::vec3 (1000.0f, 941.0f, 94.0f), glm::vec3 (6.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-156.0 1049.0 -98.0', '38 31 16', 13, 0);
	qc::make_way (glm::vec3 (-156.0f, 1049.0f, -98.0f), glm::vec3 (38.0f, 31.0f, 16.0f), 13.0f, 0.0f);
	// make_way('104.0 1392.0  46.0', '44 11 0', 0, 128);
	qc::make_way (glm::vec3 (104.0f, 1392.0f, 46.0f), glm::vec3 (44.0f, 11.0f, 0.0f), 0.0f, 128.0f);
	// make_way('280.0 1416.0 -98.0', '12 0 0', 0, 0);
	qc::make_way (glm::vec3 (280.0f, 1416.0f, -98.0f), glm::vec3 (12.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('280.0 1416.0  46.0', '18 9 42', 0, 128);
	qc::make_way (glm::vec3 (280.0f, 1416.0f, 46.0f), glm::vec3 (18.0f, 9.0f, 42.0f), 0.0f, 128.0f);
	// make_way('-656.0 1417.0  46.0', '25 26 39', 0, 0);
	qc::make_way (glm::vec3 (-656.0f, 1417.0f, 46.0f), glm::vec3 (25.0f, 26.0f, 39.0f), 0.0f, 0.0f);
	// make_way('-263.0 723.0 -98.0', '15 16 0', 0, 0);
	qc::make_way (glm::vec3 (-263.0f, 723.0f, -98.0f), glm::vec3 (15.0f, 16.0f, 0.0f), 0.0f, 0.0f);
	// make_way('-203.0 769.0  46.0', '48 22 38', 0, 0);
	qc::make_way (glm::vec3 (-203.0f, 769.0f, 46.0f), glm::vec3 (48.0f, 22.0f, 38.0f), 0.0f, 0.0f);
	// make_way(' 82.0 763.0  46.0', '21 47 50', 15, 0);
	qc::make_way (glm::vec3 (82.0f, 763.0f, 46.0f), glm::vec3 (21.0f, 47.0f, 50.0f), 15.0f, 0.0f);
	// make_way('348.0 758.0  46.0', '34 0 0', 0, 256);
	qc::make_way (glm::vec3 (348.0f, 758.0f, 46.0f), glm::vec3 (34.0f, 0.0f, 0.0f), 0.0f, 256.0f);
	// make_way('141.0 764.0  46.0', '49 0 0', 0, 256);
	qc::make_way (glm::vec3 (141.0f, 764.0f, 46.0f), glm::vec3 (49.0f, 0.0f, 0.0f), 0.0f, 256.0f);
	// make_way('488.0 607.0  46.0', '52 20 21', 0, 0);
	qc::make_way (glm::vec3 (488.0f, 607.0f, 46.0f), glm::vec3 (52.0f, 20.0f, 21.0f), 0.0f, 0.0f);
	// make_way('482.0 683.0  54.0', '51 34 0', 0, 0);
	qc::make_way (glm::vec3 (482.0f, 683.0f, 54.0f), glm::vec3 (51.0f, 34.0f, 0.0f), 0.0f, 0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void map_dm1 ()
{
	float* const qg = qcvm->globals;
	qc::map_dm1 ();
	QCPP_DONEG ();
}
} // namespace qct
