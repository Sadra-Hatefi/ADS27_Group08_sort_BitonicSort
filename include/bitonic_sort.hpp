// Headers and Libraries

#pragma once

#include "sort_buffer.hpp"
#include "ADS_metrics.hpp"

namespace heritage {

    void sort(SortBuffer& buf, SortMetrics& metrics, bool is_ascending);

} // Define the heritage namespace which includes the reference to the buffer containing the elements and the metrics.