# Modified Julian Date Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The Modified Julian Date removes 2400000.5 from the Julian Date. Its integer boundary therefore falls at midnight. The origin is midnight on 17 November 1858. The smaller magnitude is convenient for civil-day observations.

Choose scale S=1000 or 100000. Compute the signed scaled integer as 40587×S + floor(U/(D/S)). Apply the sign to the entire magnitude. The next change lies on the grid D/S. To invert a scaled value subtract the scaled epoch first and multiply by D/S using wide intermediates. The decimal display always truncates towards the preceding grid point, even before zero.
