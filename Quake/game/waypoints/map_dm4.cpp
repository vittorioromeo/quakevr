// map_dm4.cpp -- the game code of QuakeC's waypoints/map_dm4.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int map_dm4 = 9651;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm4.qc:9
void map_dm4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm4);
	qc::make_way (glm::vec3 (776.0f, -808.0f, -210.0f), glm::vec3 (33.0f, 34.0f, 47.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (272.0f, -952.0f, 46.0f), glm::vec3 (18.0f, 17.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (112.0f, -1136.0f, -82.0f), glm::vec3 (57.0f, 16.0f, 8.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (784.0f, -176.0f, 46.0f), glm::vec3 (22.0f, 0.0f, 28.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-64.0f, -232.0f, -50.0f), glm::vec3 (24.0f, 27.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-64.0f, 512.0f, -274.0f), glm::vec3 (46.0f, 59.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (428.0f, -966.0f, -82.0f), glm::vec3 (57.0f, 9.0f, 8.0f), 58.0f, 0.0f);
	qc::make_way (glm::vec3 (134.0f, -820.0f, -82.0f), glm::vec3 (3.0f, 57.0f, 58.0f), 7.0f, 0.0f);
	qc::make_way (glm::vec3 (426.0f, -790.0f, -82.0f), glm::vec3 (58.0f, 57.0f, 7.0f), 3.0f, 0.0f);
	qc::make_way (glm::vec3 (336.0f, -732.0f, -82.0f), glm::vec3 (58.0f, 54.0f, 0.0f), 11.0f, 0.0f);
	qc::make_way (glm::vec3 (354.0f, -471.0f, -86.0f), glm::vec3 (55.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (188.0f, -408.0f, -82.0f), glm::vec3 (54.0f, 11.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (505.0f, -318.0f, -82.0f), glm::vec3 (54.0f, 15.0f, 14.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (512.0f, -97.0f, -82.0f), glm::vec3 (13.0f, 15.0f, 53.0f), 35.0f, 0.0f);
	qc::make_way (glm::vec3 (631.0f, -386.0f, -82.0f), glm::vec3 (13.0f, 14.0f, 35.0f), 0.0f, 4.0f);
	qc::make_way (glm::vec3 (337.0f, -1206.0f, -2.0f), glm::vec3 (3.0f, 17.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (334.0f, -1016.0f, 46.0f), glm::vec3 (16.0f, 18.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (337.0f, -863.0f, 42.0f), glm::vec3 (17.0f, 19.0f, 43.0f), 0.0f, 4.0f);
	qc::make_way (glm::vec3 (337.0f, -737.0f, 46.0f), glm::vec3 (18.0f, 20.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (337.0f, -508.0f, 46.0f), glm::vec3 (19.0f, 21.0f, 23.0f), 13.0f, 0.0f);
	qc::make_way (glm::vec3 (516.0f, -468.0f, 46.0f), glm::vec3 (20.0f, 54.0f, 13.0f), 22.0f, 0.0f);
	qc::make_way (glm::vec3 (610.0f, -180.0f, 46.0f), glm::vec3 (21.0f, 4.0f, 51.0f), 14.0f, 0.0f);
	qc::make_way (glm::vec3 (120.0f, -478.0f, 46.0f), glm::vec3 (20.0f, 24.0f, 54.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (143.0f, -303.0f, -34.0f), glm::vec3 (23.0f, 25.0f, 5.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (160.0f, -183.0f, -50.0f), glm::vec3 (24.0f, 52.0f, 0.0f), 0.0f, 384.0f);
	qc::make_way (glm::vec3 (199.0f, 76.0f, -82.0f), glm::vec3 (52.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-120.0f, -518.0f, -50.0f), glm::vec3 (5.0f, 28.0f, 56.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (868.0f, -176.0f, 46.0f), glm::vec3 (48.0f, 4.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (847.0f, -578.0f, 46.0f), glm::vec3 (48.0f, 30.0f, 31.0f), 1.0f, 0.0f);
	qc::make_way (glm::vec3 (1121.0f, -593.0f, 46.0f), glm::vec3 (29.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (983.0f, -457.0f, -82.0f), glm::vec3 (32.0f, 33.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (993.0f, -594.0f, -82.0f), glm::vec3 (31.0f, 33.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (772.0f, -471.0f, -82.0f), glm::vec3 (32.0f, 31.0f, 1.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (368.0f, -92.0f, -274.0f), glm::vec3 (35.0f, 44.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (375.0f, -239.0f, -274.0f), glm::vec3 (34.0f, 41.0f, 36.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-49.0f, -234.0f, -274.0f), glm::vec3 (35.0f, 37.0f, 42.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-56.0f, 75.0f, -274.0f), glm::vec3 (36.0f, 38.0f, 46.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (69.0f, 70.0f, -274.0f), glm::vec3 (37.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (620.0f, -242.0f, -274.0f), glm::vec3 (41.0f, 40.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (624.0f, -42.0f, -274.0f), glm::vec3 (39.0f, 45.0f, 49.0f), 43.0f, 0.0f);
	qc::make_way (glm::vec3 (514.0f, -240.0f, -274.0f), glm::vec3 (35.0f, 39.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (206.0f, -245.0f, -274.0f), glm::vec3 (14.0f, 0.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (626.0f, 58.0f, -274.0f), glm::vec3 (49.0f, 18.0f, 45.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (369.0f, 65.0f, -266.0f), glm::vec3 (34.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (701.0f, 66.0f, -274.0f), glm::vec3 (40.0f, 49.0f, 43.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-60.0f, 334.0f, -274.0f), glm::vec3 (37.0f, 6.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (752.0f, -502.0f, -82.0f), glm::vec3 (48.0f, 0.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (856.0f, -391.0f, 46.0f), glm::vec3 (28.0f, 29.0f, 33.0f), 31.0f, 0.0f);
	qc::make_way (glm::vec3 (553.0f, 66.0f, -274.0f), glm::vec3 (43.0f, 45.0f, 40.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (557.0f, -45.0f, 46.0f), glm::vec3 (51.0f, 14.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (605.0f, -113.0f, 46.0f), glm::vec3 (22.0f, 50.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (173.0f, -60.0f, -82.0f), glm::vec3 (25.0f, 26.0f, 0.0f), 0.0f, 384.0f);
	qc::make_way (glm::vec3 (224.0f, -59.0f, -82.0f), glm::vec3 (26.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (335.0f, -431.0f, -82.0f), glm::vec3 (35.0f, 13.0f, 12.0f), 10.0f, 0.0f);
	qc::make_way (glm::vec3 (434.0f, -390.0f, -82.0f), glm::vec3 (22.0f, 0.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (-183.0f, -472.0f, -50.0f), glm::vec3 (27.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (314.0f, -1027.0f, -82.0f), glm::vec3 (58.0f, 3.0f, 7.0f), 9.0f, 0.0f);
	qc::make_way (glm::vec3 (336.0f, -801.0f, -82.0f), glm::vec3 (10.0f, 9.0f, 8.0f), 57.0f, 0.0f);
	qc::make_way (glm::vec3 (-61.0f, 573.0f, -274.0f), glm::vec3 (6.0f, 0.0f, 0.0f), 0.0f, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
