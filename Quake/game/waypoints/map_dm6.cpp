// map_dm6.cpp -- the game code of QuakeC's waypoints/map_dm6.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int map_dm6 = 9653;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm6.qc:9
void map_dm6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm6);
	// make_way('760.0 -1080.0 278.0', '2 8 47', 0, 0);
	qc::make_way (glm::vec3 (760.0f, -1080.0f, 278.0f), glm::vec3 (2.0f, 8.0f, 47.0f), 0.0f, 0.0f);
	// make_way('830.0 -880.0 278.0', '1 3 0', 0, 0);
	qc::make_way (glm::vec3 (830.0f, -880.0f, 278.0f), glm::vec3 (1.0f, 3.0f, 0.0f), 0.0f, 0.0f);
	// make_way('994.0 -852.0 278.0', '2 4 0', 0, 0);
	qc::make_way (glm::vec3 (994.0f, -852.0f, 278.0f), glm::vec3 (2.0f, 4.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1213.0 -878.0 278.0', '3 5 0', 0, 0);
	qc::make_way (glm::vec3 (1213.0f, -878.0f, 278.0f), glm::vec3 (3.0f, 5.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1226.0 -1088.0 278.0', '4 6 0', 10, 0);
	qc::make_way (glm::vec3 (1226.0f, -1088.0f, 278.0f), glm::vec3 (4.0f, 6.0f, 0.0f), 10.0f, 0.0f);
	// make_way('1199.0 -1302.0 278.0', '5 7 0', 0, 0);
	qc::make_way (glm::vec3 (1199.0f, -1302.0f, 278.0f), glm::vec3 (5.0f, 7.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1040.0 -1349.0 278.0', '6 8 0', 0, 0);
	qc::make_way (glm::vec3 (1040.0f, -1349.0f, 278.0f), glm::vec3 (6.0f, 8.0f, 0.0f), 0.0f, 0.0f);
	// make_way('856.0 -1313.0 278.0', '7 1 0', 0, 0);
	qc::make_way (glm::vec3 (856.0f, -1313.0f, 278.0f), glm::vec3 (7.0f, 1.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1033.0 -1466.0 278.0', '7 0 0', 0, 0);
	qc::make_way (glm::vec3 (1033.0f, -1466.0f, 278.0f), glm::vec3 (7.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1519.0 -1087.0 231.0', '11 5 0', 0, 0);
	qc::make_way (glm::vec3 (1519.0f, -1087.0f, 231.0f), glm::vec3 (11.0f, 5.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1761.0 -1087.0 190.0', '10 12 0', 0, 0);
	qc::make_way (glm::vec3 (1761.0f, -1087.0f, 190.0f), glm::vec3 (10.0f, 12.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1763.0 -908.0 190.0', '11 13 54', 0, 0);
	qc::make_way (glm::vec3 (1763.0f, -908.0f, 190.0f), glm::vec3 (11.0f, 13.0f, 54.0f), 0.0f, 0.0f);
	// make_way('1764.0 -706.0 190.0', '12 14 53', 0, 0);
	qc::make_way (glm::vec3 (1764.0f, -706.0f, 190.0f), glm::vec3 (12.0f, 14.0f, 53.0f), 0.0f, 0.0f);
	// make_way('1766.0 -418.0 190.0', '13 18 15', 23, 0);
	qc::make_way (glm::vec3 (1766.0f, -418.0f, 190.0f), glm::vec3 (13.0f, 18.0f, 15.0f), 23.0f, 0.0f);
	// make_way('1883.0 -420.0 190.0', '14 16 0', 0, 0);
	qc::make_way (glm::vec3 (1883.0f, -420.0f, 190.0f), glm::vec3 (14.0f, 16.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1891.0 -157.0 190.0', '15 17 0', 0, 0);
	qc::make_way (glm::vec3 (1891.0f, -157.0f, 190.0f), glm::vec3 (15.0f, 17.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1628.0 -158.0 190.0', '16 18 0', 0, 0);
	qc::make_way (glm::vec3 (1628.0f, -158.0f, 190.0f), glm::vec3 (16.0f, 18.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1629.0 -278.0 190.0', '17 19 14', 23, 0);
	qc::make_way (glm::vec3 (1629.0f, -278.0f, 190.0f), glm::vec3 (17.0f, 19.0f, 14.0f), 23.0f, 0.0f);
	// make_way('1318.0 -319.0 190.0', '18 21 23', 0, 0);
	qc::make_way (glm::vec3 (1318.0f, -319.0f, 190.0f), glm::vec3 (18.0f, 21.0f, 23.0f), 0.0f, 0.0f);
	// make_way(' 87.0 -1522.0  62.0', '41 0 0', 0, 0);
	qc::make_way (glm::vec3 (87.0f, -1522.0f, 62.0f), glm::vec3 (41.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1293.0 -555.0 190.0', '19 22 0', 0, 0);
	qc::make_way (glm::vec3 (1293.0f, -555.0f, 190.0f), glm::vec3 (19.0f, 22.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1670.0 -535.0  62.0', '23 31 21', 0, 0);
	qc::make_way (glm::vec3 (1670.0f, -535.0f, 62.0f), glm::vec3 (23.0f, 31.0f, 21.0f), 0.0f, 0.0f);
	// make_way('1556.0 -438.0  62.0', '22 24 52', 0, 0);
	qc::make_way (glm::vec3 (1556.0f, -438.0f, 62.0f), glm::vec3 (22.0f, 24.0f, 52.0f), 0.0f, 0.0f);
	// make_way('1381.0 -429.0  62.0', '23 25 58', 0, 0);
	qc::make_way (glm::vec3 (1381.0f, -429.0f, 62.0f), glm::vec3 (23.0f, 25.0f, 58.0f), 0.0f, 0.0f);
	// make_way('1016.0 -416.0  62.0', '24 0 0', 0, 0);
	qc::make_way (glm::vec3 (1016.0f, -416.0f, 62.0f), glm::vec3 (24.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('852.0 -1085.0 -22.0', '27 33 65', 69, 0);
	qc::make_way (glm::vec3 (852.0f, -1085.0f, -22.0f), glm::vec3 (27.0f, 33.0f, 65.0f), 69.0f, 0.0f);
	// make_way('832.0 -1085.0 -258.0', '28 0 0', 0, 0);
	qc::make_way (glm::vec3 (832.0f, -1085.0f, -258.0f), glm::vec3 (28.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('513.0 -1091.0 -258.0', '27 68 0', 0, 2);
	qc::make_way (glm::vec3 (513.0f, -1091.0f, -258.0f), glm::vec3 (27.0f, 68.0f, 0.0f), 0.0f, 2.0f);
	// make_way('1380.0 -1096.0  14.0', '32 30 0', 0, 0);
	qc::make_way (glm::vec3 (1380.0f, -1096.0f, 14.0f), glm::vec3 (32.0f, 30.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1730.0 -1099.0  62.0', '29 31 0', 0, 0);
	qc::make_way (glm::vec3 (1730.0f, -1099.0f, 62.0f), glm::vec3 (29.0f, 31.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1720.0 -824.0  62.0', '30 22 0', 0, 0);
	qc::make_way (glm::vec3 (1720.0f, -824.0f, 62.0f), glm::vec3 (30.0f, 22.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1226.0 -1087.0 -18.0', '29 68 67', 66, 0);
	qc::make_way (glm::vec3 (1226.0f, -1087.0f, -18.0f), glm::vec3 (29.0f, 68.0f, 67.0f), 66.0f, 0.0f);
	// make_way('1020.0 -1257.0  -2.0', '69 34 26', 68, 0);
	qc::make_way (glm::vec3 (1020.0f, -1257.0f, -2.0f), glm::vec3 (69.0f, 34.0f, 26.0f), 68.0f, 0.0f);
	// make_way('1020.0 -1665.0  62.0', '33 35 0', 0, 0);
	qc::make_way (glm::vec3 (1020.0f, -1665.0f, 62.0f), glm::vec3 (33.0f, 35.0f, 0.0f), 0.0f, 0.0f);
	// make_way('685.0 -1662.0  62.0', '34 36 0', 0, 0);
	qc::make_way (glm::vec3 (685.0f, -1662.0f, 62.0f), glm::vec3 (34.0f, 36.0f, 0.0f), 0.0f, 0.0f);
	// make_way('517.0 -1660.0  62.0', '48 57 40', 35, 0);
	qc::make_way (glm::vec3 (517.0f, -1660.0f, 62.0f), glm::vec3 (48.0f, 57.0f, 40.0f), 35.0f, 0.0f);
	// make_way('576.0 -1088.0 131.0', '59 38 0', 0, 0);
	qc::make_way (glm::vec3 (576.0f, -1088.0f, 131.0f), glm::vec3 (59.0f, 38.0f, 0.0f), 0.0f, 0.0f);
	// make_way('703.0 -1090.0  81.0', '26 37 33', 65, 0);
	qc::make_way (glm::vec3 (703.0f, -1090.0f, 81.0f), glm::vec3 (26.0f, 37.0f, 33.0f), 65.0f, 0.0f);
	// make_way('201.0 -895.0 158.0', '63 57 59', 0, 2);
	qc::make_way (glm::vec3 (201.0f, -895.0f, 158.0f), glm::vec3 (63.0f, 57.0f, 59.0f), 0.0f, 2.0f);
	// make_way('247.0 -1654.0  62.0', '36 41 57', 56, 0);
	qc::make_way (glm::vec3 (247.0f, -1654.0f, 62.0f), glm::vec3 (36.0f, 41.0f, 57.0f), 56.0f, 0.0f);
	// make_way(' 87.0 -1612.0  62.0', '40 42 56', 0, 0);
	qc::make_way (glm::vec3 (87.0f, -1612.0f, 62.0f), glm::vec3 (40.0f, 42.0f, 56.0f), 0.0f, 0.0f);
	// make_way(' 80.0 -1758.0  62.0', '56 41 43', 51, 0);
	qc::make_way (glm::vec3 (80.0f, -1758.0f, 62.0f), glm::vec3 (56.0f, 41.0f, 43.0f), 51.0f, 0.0f);
	// make_way(' 72.0 -2008.0 110.0', '42 44 0', 0, 0);
	qc::make_way (glm::vec3 (72.0f, -2008.0f, 110.0f), glm::vec3 (42.0f, 44.0f, 0.0f), 0.0f, 0.0f);
	// make_way('426.0 -2007.0 190.0', '43 45 0', 0, 0);
	qc::make_way (glm::vec3 (426.0f, -2007.0f, 190.0f), glm::vec3 (43.0f, 45.0f, 0.0f), 0.0f, 0.0f);
	// make_way('446.0 -1681.0 254.0', '44 62 40', 57, 0);
	qc::make_way (glm::vec3 (446.0f, -1681.0f, 254.0f), glm::vec3 (44.0f, 62.0f, 40.0f), 57.0f, 0.0f);
	// make_way('464.0 -1366.0 278.0', '62 47 0', 0, 0);
	qc::make_way (glm::vec3 (464.0f, -1366.0f, 278.0f), glm::vec3 (62.0f, 47.0f, 0.0f), 0.0f, 0.0f);
	// make_way('408.0 -1088.0 278.0', '46 1 0', 0, 0);
	qc::make_way (glm::vec3 (408.0f, -1088.0f, 278.0f), glm::vec3 (46.0f, 1.0f, 0.0f), 0.0f, 0.0f);
	// make_way('512.0 -1901.0  62.0', '36 49 51', 0, 0);
	qc::make_way (glm::vec3 (512.0f, -1901.0f, 62.0f), glm::vec3 (36.0f, 49.0f, 51.0f), 0.0f, 0.0f);
	// make_way('507.0 -2037.0  62.0', '48 50 0', 0, 0);
	qc::make_way (glm::vec3 (507.0f, -2037.0f, 62.0f), glm::vec3 (48.0f, 50.0f, 0.0f), 0.0f, 0.0f);
	// make_way('355.0 -2040.0  62.0', '49 51 57', 0, 0);
	qc::make_way (glm::vec3 (355.0f, -2040.0f, 62.0f), glm::vec3 (49.0f, 51.0f, 57.0f), 0.0f, 0.0f);
	// make_way('298.0 -1906.0  62.0', '42 50 48', 0, 0);
	qc::make_way (glm::vec3 (298.0f, -1906.0f, 62.0f), glm::vec3 (42.0f, 50.0f, 48.0f), 0.0f, 0.0f);
	// make_way('1613.0 -426.0  62.0', '14 18 0', 0, 4096);
	qc::make_way (glm::vec3 (1613.0f, -426.0f, 62.0f), glm::vec3 (14.0f, 18.0f, 0.0f), 0.0f, 4096.0f);
	// make_way('1648.0 -702.0 137.0', '31 22 0', 0, 0);
	qc::make_way (glm::vec3 (1648.0f, -702.0f, 137.0f), glm::vec3 (31.0f, 22.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1648.0 -911.0 128.0', '30 31 0', 0, 0);
	qc::make_way (glm::vec3 (1648.0f, -911.0f, 128.0f), glm::vec3 (30.0f, 31.0f, 0.0f), 0.0f, 0.0f);
	// make_way('211.0 -1225.0 134.0', '63 59 0', 0, 0);
	qc::make_way (glm::vec3 (211.0f, -1225.0f, 134.0f), glm::vec3 (63.0f, 59.0f, 0.0f), 0.0f, 0.0f);
	// make_way('151.0 -1785.0  70.0', '42 41 51', 39, 8);
	qc::make_way (glm::vec3 (151.0f, -1785.0f, 70.0f), glm::vec3 (42.0f, 41.0f, 51.0f), 39.0f, 8.0f);
	// make_way('323.0 -1785.0  78.0', '40 50 36', 39, 8);
	qc::make_way (glm::vec3 (323.0f, -1785.0f, 78.0f), glm::vec3 (40.0f, 50.0f, 36.0f), 39.0f, 8.0f);
	// make_way('1379.0 -589.0  62.0', '24 0 0', 0, 0);
	qc::make_way (glm::vec3 (1379.0f, -589.0f, 62.0f), glm::vec3 (24.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('305.0 -1088.0 150.0', '63 55 39', 37, 0);
	qc::make_way (glm::vec3 (305.0f, -1088.0f, 150.0f), glm::vec3 (63.0f, 55.0f, 39.0f), 37.0f, 0.0f);
	// make_way('896.0 -1464.0 278.0', '9 0 0', 0, 0);
	qc::make_way (glm::vec3 (896.0f, -1464.0f, 278.0f), glm::vec3 (9.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('232.0 -1512.0  62.0', '20 0 0', 0, 0);
	qc::make_way (glm::vec3 (232.0f, -1512.0f, 62.0f), glm::vec3 (20.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('456.0 -1504.0 278.0', '46 45 0', 0, 0);
	qc::make_way (glm::vec3 (456.0f, -1504.0f, 278.0f), glm::vec3 (46.0f, 45.0f, 0.0f), 0.0f, 0.0f);
	// make_way('202.0 -1109.0 134.0', '59 39 55', 0, 0);
	qc::make_way (glm::vec3 (202.0f, -1109.0f, 134.0f), glm::vec3 (59.0f, 39.0f, 55.0f), 0.0f, 0.0f);
	// make_way('1051.0 -529.0  62.0', '25 66 0', 0, 0);
	qc::make_way (glm::vec3 (1051.0f, -529.0f, 62.0f), glm::vec3 (25.0f, 66.0f, 0.0f), 0.0f, 0.0f);
	// make_way('921.0 -961.0 -18.0', '66 26 69', 0, 0);
	qc::make_way (glm::vec3 (921.0f, -961.0f, -18.0f), glm::vec3 (66.0f, 26.0f, 69.0f), 0.0f, 0.0f);
	// make_way('1028.0 -812.0  30.0', '65 64 68', 32, 0);
	qc::make_way (glm::vec3 (1028.0f, -812.0f, 30.0f), glm::vec3 (65.0f, 64.0f, 68.0f), 32.0f, 0.0f);
	// make_way('1262.0 -1248.0 -18.0', '32 0 0', 0, 0);
	qc::make_way (glm::vec3 (1262.0f, -1248.0f, -18.0f), glm::vec3 (32.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// make_way('1088.0 -1094.0 -10.0', '66 32 33', 57, 8);
	qc::make_way (glm::vec3 (1088.0f, -1094.0f, -10.0f), glm::vec3 (66.0f, 32.0f, 33.0f), 57.0f, 8.0f);
	// make_way('951.0 -1095.0 -10.0', '65 33 26', 57, 8);
	qc::make_way (glm::vec3 (951.0f, -1095.0f, -10.0f), glm::vec3 (65.0f, 33.0f, 26.0f), 57.0f, 8.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void map_dm6 ()
{
	float* const qg = qcvm->globals;
	qc::map_dm6 ();
	QCPP_DONEG ();
}
} // namespace qct
