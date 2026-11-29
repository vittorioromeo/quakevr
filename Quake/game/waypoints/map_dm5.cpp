// map_dm5.cpp -- the game code of QuakeC's waypoints/map_dm5.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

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
} // namespace

namespace qc
{

// waypoints/map_dm5.qc:9
void map_dm5 ()
{
	QCPP_ENTERF(9652, 5);
	// make_way(' 90.0 -380.0  62.0', '2 10 17', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(90.0f, -380.0f, 62.0f));
	QSETV(OFS_PARM1, glm::vec3(2.0f, 10.0f, 17.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442226, 4, qct::make_way);
	// make_way('-89.0 -373.0  62.0', '3 1 26', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-89.0f, -373.0f, 62.0f));
	QSETV(OFS_PARM1, glm::vec3(3.0f, 1.0f, 26.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442231, 4, qct::make_way);
	// make_way('-71.0 321.0  62.0', '11 5 2', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-71.0f, 321.0f, 62.0f));
	QSETV(OFS_PARM1, glm::vec3(11.0f, 5.0f, 2.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442236, 4, qct::make_way);
	// make_way('504.0 348.0  14.0', '0 5 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(504.0f, 348.0f, 14.0f));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 5.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442241, 4, qct::make_way);
	// make_way('287.0 374.0 -10.0', '4 43 3', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(287.0f, 374.0f, -10.0f));
	QSETV(OFS_PARM1, glm::vec3(4.0f, 43.0f, 3.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442246, 4, qct::make_way);
	// make_way('296.0 -97.0 -90.0', '0 7 43', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(296.0f, -97.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 7.0f, 43.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442251, 4, qct::make_way);
	// make_way('657.0 -50.0  14.0', '6 41 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(657.0f, -50.0f, 14.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 41.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442256, 4, qct::make_way);
	// make_way('281.0 -315.0 -90.0', '6 41 39', 0, 65536);
	QSETV(OFS_PARM0, glm::vec3(281.0f, -315.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 41.0f, 39.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 65536.0f;
	QCPP_CALL(442261, 4, qct::make_way);
	// make_way('225.0 -587.0 -90.0', '0 39 10', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(225.0f, -587.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 39.0f, 10.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442266, 4, qct::make_way);
	// make_way(' 54.0 -601.0 -90.0', '9 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(54.0f, -601.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(9.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442271, 4, qct::make_way);
	// make_way('-72.0 512.0  62.0', '3 12 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-72.0f, 512.0f, 62.0f));
	QSETV(OFS_PARM1, glm::vec3(3.0f, 12.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442276, 4, qct::make_way);
	// make_way('107.0 694.0 142.0', '11 46 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(107.0f, 694.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(11.0f, 46.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442281, 4, qct::make_way);
	// make_way('816.0 371.0 238.0', '16 44 25', 0, 4);
	QSETV(OFS_PARM0, glm::vec3(816.0f, 371.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(16.0f, 44.0f, 25.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4.0f;
	QCPP_CALL(442286, 4, qct::make_way);
	// make_way('287.0 208.0 142.0', '33 0 0', 0, 32768);
	QSETV(OFS_PARM0, glm::vec3(287.0f, 208.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(33.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 32768.0f;
	QCPP_CALL(442291, 4, qct::make_way);
	// make_way('259.0 939.0 142.0', '35 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(259.0f, 939.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(35.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442296, 4, qct::make_way);
	// make_way('451.0 686.0 142.0', '46 13 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(451.0f, 686.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(46.0f, 13.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442301, 4, qct::make_way);
	// make_way('144.0 -344.0  62.0', '1 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(144.0f, -344.0f, 62.0f));
	QSETV(OFS_PARM1, glm::vec3(1.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442306, 4, qct::make_way);
	// make_way('271.0 368.0 238.0', '44 19 14', 33, 0);
	QSETV(OFS_PARM0, glm::vec3(271.0f, 368.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(44.0f, 19.0f, 14.0f));
	F(OFS_PARM2) = 33.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442311, 4, qct::make_way);
	// make_way('-97.0 373.0 238.0', '18 20 32', 11, 0);
	QSETV(OFS_PARM0, glm::vec3(-97.0f, 373.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(18.0f, 20.0f, 32.0f));
	F(OFS_PARM2) = 11.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442316, 4, qct::make_way);
	// make_way('-98.0 -227.0 238.0', '19 31 30', 21, 0);
	QSETV(OFS_PARM0, glm::vec3(-98.0f, -227.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(19.0f, 31.0f, 30.0f));
	F(OFS_PARM2) = 21.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442321, 4, qct::make_way);
	// make_way('-96.0 -776.0 238.0', '22 20 34', 10, 0);
	QSETV(OFS_PARM0, glm::vec3(-96.0f, -776.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(22.0f, 20.0f, 34.0f));
	F(OFS_PARM2) = 10.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442326, 4, qct::make_way);
	// make_way('363.0 -768.0 238.0', '21 42 38', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(363.0f, -768.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(21.0f, 42.0f, 38.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442331, 4, qct::make_way);
	// make_way('160.0 -224.0 238.0', '20 30 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(160.0f, -224.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(20.0f, 30.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442336, 4, qct::make_way);
	// make_way('893.0 -768.0 238.0', '29 48 25', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(893.0f, -768.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(29.0f, 48.0f, 25.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442341, 4, qct::make_way);
	// make_way('1003.0 -767.0 238.0', '24 13 0', 0, 2);
	QSETV(OFS_PARM0, glm::vec3(1003.0f, -767.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(24.0f, 13.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 2.0f;
	QCPP_CALL(442346, 4, qct::make_way);
	// make_way('-81.0 -767.0  62.0', '2 27 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-81.0f, -767.0f, 62.0f));
	QSETV(OFS_PARM1, glm::vec3(2.0f, 27.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442351, 4, qct::make_way);
	// make_way('397.0 -766.0 142.0', '0 26 38', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(397.0f, -766.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 26.0f, 38.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442356, 4, qct::make_way);
	// make_way('338.0 -389.0 142.0', '0 8 0', 38, 0);
	QSETV(OFS_PARM0, glm::vec3(338.0f, -389.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 8.0f, 0.0f));
	F(OFS_PARM2) = 38.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442361, 4, qct::make_way);
	// make_way('880.0 -256.0 238.0', '45 24 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(880.0f, -256.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(45.0f, 24.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442366, 4, qct::make_way);
	// make_way('321.0 -224.0 238.0', '20 45 28', 23, 0);
	QSETV(OFS_PARM0, glm::vec3(321.0f, -224.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(20.0f, 45.0f, 28.0f));
	F(OFS_PARM2) = 23.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442371, 4, qct::make_way);
	// make_way('-180.0 -201.0 190.0', '2 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-180.0f, -201.0f, 190.0f));
	QSETV(OFS_PARM1, glm::vec3(2.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442376, 4, qct::make_way);
	// make_way('-178.0 376.0 185.0', '3 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-178.0f, 376.0f, 185.0f));
	QSETV(OFS_PARM1, glm::vec3(3.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442381, 4, qct::make_way);
	// make_way('288.0 448.0 142.0', '14 4 3', 47, 0);
	QSETV(OFS_PARM0, glm::vec3(288.0f, 448.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(14.0f, 4.0f, 3.0f));
	F(OFS_PARM2) = 47.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442386, 4, qct::make_way);
	// make_way('-169.0 -825.0 188.0', '26 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-169.0f, -825.0f, 188.0f));
	QSETV(OFS_PARM1, glm::vec3(26.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442391, 4, qct::make_way);
	// make_way('288.0 1007.0 142.0', '15 46 0', 0, 32768);
	QSETV(OFS_PARM0, glm::vec3(288.0f, 1007.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(15.0f, 46.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 32768.0f;
	QCPP_CALL(442396, 4, qct::make_way);
	// make_way('621.0 -544.0 190.0', '37 0 38', 48, 0);
	QSETV(OFS_PARM0, glm::vec3(621.0f, -544.0f, 190.0f));
	QSETV(OFS_PARM1, glm::vec3(37.0f, 0.0f, 38.0f));
	F(OFS_PARM2) = 48.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442401, 4, qct::make_way);
	// make_way('663.0 -326.0 142.0', '36 38 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(663.0f, -326.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(36.0f, 38.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442406, 4, qct::make_way);
	// make_way('499.0 -498.0 174.0', '27 28 36', 37, 0);
	QSETV(OFS_PARM0, glm::vec3(499.0f, -498.0f, 174.0f));
	QSETV(OFS_PARM1, glm::vec3(27.0f, 28.0f, 36.0f));
	F(OFS_PARM2) = 37.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442411, 4, qct::make_way);
	// make_way('407.0 -392.0 -90.0', '40 9 8', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(407.0f, -392.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(40.0f, 9.0f, 8.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442416, 4, qct::make_way);
	// make_way('548.0 -309.0 -90.0', '41 39 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(548.0f, -309.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(41.0f, 39.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442421, 4, qct::make_way);
	// make_way('544.0 -53.0 -90.0', '8 7 40', 6, 0);
	QSETV(OFS_PARM0, glm::vec3(544.0f, -53.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(8.0f, 7.0f, 40.0f));
	F(OFS_PARM2) = 6.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442426, 4, qct::make_way);
	// make_way('489.0 -769.0 238.0', '23 22 48', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(489.0f, -769.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(23.0f, 22.0f, 48.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442431, 4, qct::make_way);
	// make_way('294.0 134.0 -90.0', '6 5 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(294.0f, 134.0f, -90.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 5.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442436, 4, qct::make_way);
	// make_way('599.0 369.0 238.0', '18 13 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(599.0f, 369.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(18.0f, 13.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442441, 4, qct::make_way);
	// make_way('664.0 -226.0 238.0', '29 30 37', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(664.0f, -226.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(29.0f, 30.0f, 37.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442446, 4, qct::make_way);
	// make_way('290.0 744.0 142.0', '47 12 16', 15, 0);
	QSETV(OFS_PARM0, glm::vec3(290.0f, 744.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(47.0f, 12.0f, 16.0f));
	F(OFS_PARM2) = 15.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442451, 4, qct::make_way);
	// make_way('288.0 619.0 142.0', '46 33 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(288.0f, 619.0f, 142.0f));
	QSETV(OFS_PARM1, glm::vec3(46.0f, 33.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442456, 4, qct::make_way);
	// make_way('640.0 -776.0 238.0', '24 42 36', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(640.0f, -776.0f, 238.0f));
	QSETV(OFS_PARM1, glm::vec3(24.0f, 42.0f, 36.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442461, 4, qct::make_way);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void map_dm5 ()
{
	float *const qg = qcvm->globals;
	qc::map_dm5 ();
	QCPP_DONEG();
}
} // namespace qct
