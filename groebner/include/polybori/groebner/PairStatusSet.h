// -*- c++ -*-
//*****************************************************************************
/** @file PairStatusSet.h 
 *
 * @author Michael Brickenstein 
 * @date 2011-06-29 
 *
 * Sparse O(1)-prolong PairStatusSet replacement to avoid O(N^2) dense bitset
 * memory blowup for systems with >100k generators.
 *
 * @par Copyright:
 *   (c) 2006-2010 by The PolyBoRi Team
 *
**/
//*****************************************************************************

#ifndef polybori_groebner_PairStatusSet_h_
#define polybori_groebner_PairStatusSet_h_

// include basic definitions
#include "groebner_defs.h"

#include <algorithm>
#include <cstdint>
#include <unordered_set>
#include <vector>

BEGIN_NAMESPACE_PBORIGB

/** @class PairStatusSet
 * @brief Sparse representation of PairStatusSet (per-row default + flipped set).
 *
 **/
class PairStatusSet{
public:
  static inline uint64_t makeKey(int i, int j) {
    return (static_cast<uint64_t>(static_cast<uint32_t>(j)) << 32) |
           static_cast<uint64_t>(static_cast<uint32_t>(i));
  }

  bool hasTRep(int ia, int ja) const {
    int i = std::min(ia, ja);
    int j = std::max(ia, ja);
    if (j < 0 || static_cast<size_t>(j) >= row_default.size()) return UNCALCULATED;
    bool def = (row_default[j] != 0);
    return (flipped.find(makeKey(i, j)) != flipped.end()) ? !def : def;
  }

  void setToHasTRep(int ia, int ja){
    int i = std::min(ia, ja);
    int j = std::max(ia, ja);
    if (j < 0 || static_cast<size_t>(j) >= row_default.size()) return;
    uint64_t k = makeKey(i, j);
    if (row_default[j] != 0) flipped.erase(k);
    else flipped.insert(k);
  }

  template <class Iterator>
  void setToHasTRep(Iterator start, Iterator finish, int ja){
    for (; start != finish; ++start)
      setToHasTRep(*start, ja);
  }

  void setToUncalculated(int ia, int ja){
    int i = std::min(ia, ja);
    int j = std::max(ia, ja);
    if (j < 0 || static_cast<size_t>(j) >= row_default.size()) return;
    uint64_t k = makeKey(i, j);
    if (row_default[j] == 0) flipped.erase(k);
    else flipped.insert(k);
  }

  template <class Iterator>
  void setToUncalculated(Iterator start, Iterator finish, int ja){
    for (; start != finish; ++start)
      setToUncalculated(*start, ja);
  }

  int prolong(bool value=UNCALCULATED){
    int s = static_cast<int>(row_default.size());
    row_default.push_back(value ? 1 : 0);
    return s;
  }

  PairStatusSet(int size=0) : row_default(size, UNCALCULATED ? 1 : 0) {}

  static const bool HAS_T_REP=true;
  static const bool UNCALCULATED=false;

protected:
  std::vector<uint8_t> row_default;
  std::unordered_set<uint64_t> flipped;
};

END_NAMESPACE_PBORIGB

#endif /* polybori_PairStatusSet_h_ */
