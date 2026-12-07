Maritime Propagation
====================

Three configurations send identical packets between stationary generic radios.
FreeSpace and LossyFlatSea use antenna heights of 5 m and 20 m with
1 km of horizontal separation. SphericalEarth uses 5 m antennas on the
equator separated by 30 km of surface distance. The radios transmit with
1 W at 162 MHz and record the desired signal power in W at the receiver.

The corresponding validation compares recorded desired signal power with
independently calculated link budgets. Antenna gain is isotropic. The
diffraction model uses actual slant distance for free-space spreading and
mean-radius surface distance for the P.526 diffraction contribution.

Sources: :source:`showcases/wireless/maritimepropagation`
