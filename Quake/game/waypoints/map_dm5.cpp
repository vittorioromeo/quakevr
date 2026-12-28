// map_dm5.cpp -- the game code of QuakeC's waypoints/map_dm5.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int map_dm5 = 9652;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm5.qc:9
void map_dm5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm5);
	qc::make_way (glm::vec3 (90.0f, -380.0f, 62.0f), glm::vec3 (2.0f, 10.0f, 17.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-89.0f, -373.0f, 62.0f), glm::vec3 (3.0f, 1.0f, 26.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-71.0f, 321.0f, 62.0f), glm::vec3 (11.0f, 5.0f, 2.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (504.0f, 348.0f, 14.0f), glm::vec3 (0.0f, 5.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (287.0f, 374.0f, -10.0f), glm::vec3 (4.0f, 43.0f, 3.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (296.0f, -97.0f, -90.0f), glm::vec3 (0.0f, 7.0f, 43.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (657.0f, -50.0f, 14.0f), glm::vec3 (6.0f, 41.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (281.0f, -315.0f, -90.0f), glm::vec3 (6.0f, 41.0f, 39.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (225.0f, -587.0f, -90.0f), glm::vec3 (0.0f, 39.0f, 10.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (54.0f, -601.0f, -90.0f), glm::vec3 (9.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-72.0f, 512.0f, 62.0f), glm::vec3 (3.0f, 12.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (107.0f, 694.0f, 142.0f), glm::vec3 (11.0f, 46.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (816.0f, 371.0f, 238.0f), glm::vec3 (16.0f, 44.0f, 25.0f), 0.0f, 4.0f);
	qc::make_way (glm::vec3 (287.0f, 208.0f, 142.0f), glm::vec3 (33.0f, 0.0f, 0.0f), 0.0f, 32768.0f);
	qc::make_way (glm::vec3 (259.0f, 939.0f, 142.0f), glm::vec3 (35.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (451.0f, 686.0f, 142.0f), glm::vec3 (46.0f, 13.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (144.0f, -344.0f, 62.0f), glm::vec3 (1.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (271.0f, 368.0f, 238.0f), glm::vec3 (44.0f, 19.0f, 14.0f), 33.0f, 0.0f);
	qc::make_way (glm::vec3 (-97.0f, 373.0f, 238.0f), glm::vec3 (18.0f, 20.0f, 32.0f), 11.0f, 0.0f);
	qc::make_way (glm::vec3 (-98.0f, -227.0f, 238.0f), glm::vec3 (19.0f, 31.0f, 30.0f), 21.0f, 0.0f);
	qc::make_way (glm::vec3 (-96.0f, -776.0f, 238.0f), glm::vec3 (22.0f, 20.0f, 34.0f), 10.0f, 0.0f);
	qc::make_way (glm::vec3 (363.0f, -768.0f, 238.0f), glm::vec3 (21.0f, 42.0f, 38.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (160.0f, -224.0f, 238.0f), glm::vec3 (20.0f, 30.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (893.0f, -768.0f, 238.0f), glm::vec3 (29.0f, 48.0f, 25.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1003.0f, -767.0f, 238.0f), glm::vec3 (24.0f, 13.0f, 0.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (-81.0f, -767.0f, 62.0f), glm::vec3 (2.0f, 27.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (397.0f, -766.0f, 142.0f), glm::vec3 (0.0f, 26.0f, 38.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (338.0f, -389.0f, 142.0f), glm::vec3 (0.0f, 8.0f, 0.0f), 38.0f, 0.0f);
	qc::make_way (glm::vec3 (880.0f, -256.0f, 238.0f), glm::vec3 (45.0f, 24.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (321.0f, -224.0f, 238.0f), glm::vec3 (20.0f, 45.0f, 28.0f), 23.0f, 0.0f);
	qc::make_way (glm::vec3 (-180.0f, -201.0f, 190.0f), glm::vec3 (2.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-178.0f, 376.0f, 185.0f), glm::vec3 (3.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (288.0f, 448.0f, 142.0f), glm::vec3 (14.0f, 4.0f, 3.0f), 47.0f, 0.0f);
	qc::make_way (glm::vec3 (-169.0f, -825.0f, 188.0f), glm::vec3 (26.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (288.0f, 1007.0f, 142.0f), glm::vec3 (15.0f, 46.0f, 0.0f), 0.0f, 32768.0f);
	qc::make_way (glm::vec3 (621.0f, -544.0f, 190.0f), glm::vec3 (37.0f, 0.0f, 38.0f), 48.0f, 0.0f);
	qc::make_way (glm::vec3 (663.0f, -326.0f, 142.0f), glm::vec3 (36.0f, 38.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (499.0f, -498.0f, 174.0f), glm::vec3 (27.0f, 28.0f, 36.0f), 37.0f, 0.0f);
	qc::make_way (glm::vec3 (407.0f, -392.0f, -90.0f), glm::vec3 (40.0f, 9.0f, 8.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (548.0f, -309.0f, -90.0f), glm::vec3 (41.0f, 39.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (544.0f, -53.0f, -90.0f), glm::vec3 (8.0f, 7.0f, 40.0f), 6.0f, 0.0f);
	qc::make_way (glm::vec3 (489.0f, -769.0f, 238.0f), glm::vec3 (23.0f, 22.0f, 48.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (294.0f, 134.0f, -90.0f), glm::vec3 (6.0f, 5.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (599.0f, 369.0f, 238.0f), glm::vec3 (18.0f, 13.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (664.0f, -226.0f, 238.0f), glm::vec3 (29.0f, 30.0f, 37.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (290.0f, 744.0f, 142.0f), glm::vec3 (47.0f, 12.0f, 16.0f), 15.0f, 0.0f);
	qc::make_way (glm::vec3 (288.0f, 619.0f, 142.0f), glm::vec3 (46.0f, 33.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (640.0f, -776.0f, 238.0f), glm::vec3 (24.0f, 42.0f, 36.0f), 0.0f, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
