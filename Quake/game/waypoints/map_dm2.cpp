// map_dm2.cpp -- the game code of QuakeC's waypoints/map_dm2.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int map_dm2 = 9649;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm2.qc:9
void map_dm2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm2);
	qc::make_way (glm::vec3 (2441.0f, -189.100006f, 46.0f), glm::vec3 (2.0f, 72.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2036.69995f, -141.600006f, 46.0f), glm::vec3 (26.0f, 1.0f, 41.0f), 46.0f, 0.0f);
	qc::make_way (glm::vec3 (2126.69995f, 238.600006f, 46.0f), glm::vec3 (0.0f, 43.0f, 41.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2615.3999f, -7.69999981f, 142.0f), glm::vec3 (68.0f, 41.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2614.6001f, -781.700012f, 142.0f), glm::vec3 (73.0f, 6.0f, 62.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2455.80005f, -830.299988f, 142.0f), glm::vec3 (5.0f, 7.0f, 48.0f), 62.0f, 0.0f);
	qc::make_way (glm::vec3 (2511.80005f, -1395.19995f, 46.0f), glm::vec3 (8.0f, 11.0f, 62.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2481.5f, -1681.30005f, 46.0f), glm::vec3 (28.0f, 9.0f, 7.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2391.6001f, -1861.90002f, 46.0f), glm::vec3 (10.0f, 8.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2184.0f, -1867.0f, 46.0f), glm::vec3 (53.0f, 9.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2741.6001f, -1424.69995f, 46.0f), glm::vec3 (7.0f, 12.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2735.0f, -1693.30005f, 142.0f), glm::vec3 (11.0f, 47.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2927.8999f, -1852.40002f, 142.0f), glm::vec3 (47.0f, 14.0f, 0.0f), 0.0f, 16.0f);
	qc::make_way (glm::vec3 (2946.3999f, -1993.69995f, 142.0f), glm::vec3 (13.0f, 37.0f, 0.0f), 0.0f, 16.0f);
	qc::make_way (glm::vec3 (2254.5f, -185.300003f, -114.0f), glm::vec3 (16.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2249.80005f, -27.2000008f, -114.0f), glm::vec3 (15.0f, 17.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2611.80005f, -8.19999981f, -50.0f), glm::vec3 (44.0f, 16.0f, 45.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1347.5f, -1024.0f, 366.0f), glm::vec3 (59.0f, 58.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2002.30005f, -1024.0f, 366.0f), glm::vec3 (35.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1330.09998f, -714.599976f, 366.0f), glm::vec3 (18.0f, 0.0f, 59.0f), 0.0f, 1024.0f);
	qc::make_way (glm::vec3 (1323.0f, -381.600006f, 206.0f), glm::vec3 (22.0f, 24.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1328.19995f, -487.0f, 206.0f), glm::vec3 (21.0f, 20.0f, 61.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1559.69995f, -654.400024f, 206.0f), glm::vec3 (0.0f, 60.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1837.40002f, -363.600006f, 206.0f), glm::vec3 (21.0f, 25.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1877.0f, -652.0f, 206.0f), glm::vec3 (24.0f, 26.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2038.30005f, -473.0f, 126.0f), glm::vec3 (2.0f, 27.0f, 50.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1683.40002f, -506.799988f, 46.0f), glm::vec3 (26.0f, 64.0f, 63.0f), 71.0f, 0.0f);
	qc::make_way (glm::vec3 (1699.30005f, -1694.59998f, 46.0f), glm::vec3 (65.0f, 8.0f, 0.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (1697.90002f, -1336.40002f, 42.0f), glm::vec3 (35.0f, 31.0f, 30.0f), 65.0f, 32784.0f);
	qc::make_way (glm::vec3 (2058.3999f, -1354.19995f, 158.0f), glm::vec3 (29.0f, 33.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1307.40002f, -1338.40002f, 166.0f), glm::vec3 (29.0f, 32.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1315.80005f, -1034.80005f, 222.0f), glm::vec3 (31.0f, 36.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2043.59998f, -1030.69995f, 222.0f), glm::vec3 (30.0f, 34.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2043.59998f, -904.299988f, 54.0f), glm::vec3 (35.0f, 0.0f, 0.0f), 0.0f, 1.0f);
	qc::make_way (glm::vec3 (1696.0f, -1037.40002f, 42.0f), glm::vec3 (64.0f, 29.0f, 55.0f), 56.0f, 32784.0f);
	qc::make_way (glm::vec3 (1307.40002f, -872.599976f, 54.0f), glm::vec3 (35.0f, 0.0f, 0.0f), 0.0f, 1.0f);
	qc::make_way (glm::vec3 (2733.5f, -2008.19995f, 142.0f), glm::vec3 (38.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2731.0f, -2283.1001f, 142.0f), glm::vec3 (37.0f, 39.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2425.1001f, -2305.69995f, 142.0f), glm::vec3 (38.0f, 40.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2423.1001f, -2444.5f, 142.0f), glm::vec3 (39.0f, 67.0f, 31.0f), 0.0f, 4.0f);
	qc::make_way (glm::vec3 (2175.6001f, -55.9000015f, 46.0f), glm::vec3 (4.0f, 2.0f, 0.0f), 3.0f, 0.0f);
	qc::make_way (glm::vec3 (2181.8999f, -2388.80005f, 222.0f), glm::vec3 (67.0f, 70.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2347.30005f, 317.0f, 30.0f), glm::vec3 (3.0f, 74.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2644.69995f, 235.199997f, -50.0f), glm::vec3 (74.0f, 17.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2806.8999f, -27.2999992f, -50.0f), glm::vec3 (18.0f, 0.0f, 0.0f), 0.0f, 1.0f);
	qc::make_way (glm::vec3 (2408.5f, -401.299988f, 30.0f), glm::vec3 (2.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2742.69995f, -1857.59998f, 142.0f), glm::vec3 (12.0f, 13.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2352.0f, -858.900024f, 78.0f), glm::vec3 (49.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2375.8999f, -685.299988f, 78.0f), glm::vec3 (48.0f, 46.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1971.30005f, -556.099976f, 126.0f), glm::vec3 (25.0f, 0.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (2429.1001f, -1968.0f, 142.0f), glm::vec3 (52.0f, 66.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (2280.0f, -1968.0f, 142.0f), glm::vec3 (51.0f, 53.0f, 0.0f), 0.0f, 160.0f);
	qc::make_way (glm::vec3 (2170.1001f, -1977.80005f, 94.0f), glm::vec3 (10.0f, 69.0f, 0.0f), 0.0f, 160.0f);
	qc::make_way (glm::vec3 (2189.69995f, -2258.80005f, 106.0f), glm::vec3 (42.0f, 0.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (1424.0f, -944.400024f, 42.0f), glm::vec3 (35.0f, 0.0f, 0.0f), 0.0f, 32768.0f);
	qc::make_way (glm::vec3 (1908.5f, -928.400024f, 42.0f), glm::vec3 (35.0f, 0.0f, 0.0f), 0.0f, 32768.0f);
	qc::make_way (glm::vec3 (1825.40002f, -1029.80005f, 366.0f), glm::vec3 (19.0f, 0.0f, 0.0f), 0.0f, 2048.0f);
	qc::make_way (glm::vec3 (1512.90002f, -1015.20001f, 366.0f), glm::vec3 (18.0f, 57.0f, 0.0f), 0.0f, 2048.0f);
	qc::make_way (glm::vec3 (1264.0f, -721.5f, 366.0f), glm::vec3 (20.0f, 22.0f, 18.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1440.59998f, -673.599976f, 206.0f), glm::vec3 (23.0f, 61.0f, 0.0f), 0.0f, 32.0f);
	qc::make_way (glm::vec3 (1449.09998f, -566.900024f, 206.0f), glm::vec3 (60.0f, 22.0f, 63.0f), 0.0f, 32.0f);
	qc::make_way (glm::vec3 (2525.8999f, -867.200012f, 142.0f), glm::vec3 (6.0f, 0.0f, 5.0f), 0.0f, 1024.0f);
	qc::make_way (glm::vec3 (1545.69995f, -488.399994f, 46.0f), glm::vec3 (27.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (1687.90002f, -744.0f, 42.0f), glm::vec3 (27.0f, 35.0f, 0.0f), 0.0f, 32784.0f);
	qc::make_way (glm::vec3 (1700.59998f, -1513.19995f, 46.0f), glm::vec3 (29.0f, 28.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2553.8999f, -1971.90002f, 142.0f), glm::vec3 (51.0f, 0.0f, 0.0f), 0.0f, 160.0f);
	qc::make_way (glm::vec3 (2160.19995f, -2469.1001f, 222.0f), glm::vec3 (42.0f, 40.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2601.19995f, -176.0f, 142.0f), glm::vec3 (4.0f, 73.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2178.19995f, -2134.19995f, 106.0f), glm::vec3 (53.0f, 54.0f, 70.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2172.0f, -2347.6001f, 110.0f), glm::vec3 (69.0f, 75.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1622.40002f, -528.700012f, 46.0f), glm::vec3 (61.0f, 0.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (2576.0f, -192.100006f, 54.0f), glm::vec3 (1.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2611.30005f, -441.299988f, 142.0f), glm::vec3 (5.0f, 68.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2456.5f, 297.299988f, -34.0f), glm::vec3 (43.0f, 44.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2168.3999f, -2336.30005f, 110.0f), glm::vec3 (76.0f, 0.0f, 0.0f), 0.0f, 16.0f);
	qc::make_way (glm::vec3 (2165.69995f, -1808.0f, 46.0f), glm::vec3 (77.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2529.3999f, -1844.5f, 46.0f), glm::vec3 (78.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2585.1001f, -1394.19995f, 46.0f), glm::vec3 (79.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2752.6001f, -1389.0f, 46.0f), glm::vec3 (80.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2734.69995f, -1822.19995f, 142.0f), glm::vec3 (81.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2980.30005f, -1832.30005f, 142.0f), glm::vec3 (82.0f, 0.0f, 0.0f), 0.0f, 16.0f);
	qc::make_way (glm::vec3 (2957.0f, -2032.19995f, 142.0f), glm::vec3 (83.0f, 0.0f, 0.0f), 0.0f, 16.0f);
	qc::make_way (glm::vec3 (2720.8999f, -2057.80005f, 150.0f), glm::vec3 (84.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2693.6001f, -2275.69995f, 142.0f), glm::vec3 (85.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2429.8999f, -2295.80005f, 142.0f), glm::vec3 (86.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (2431.5f, -2115.80005f, 142.0f), glm::vec3 (51.0f, 0.0f, 0.0f), 0.0f, 32784.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
