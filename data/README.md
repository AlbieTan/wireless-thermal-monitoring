# Experimental records

[CSV](temperature-tests.csv) · [Spreadsheet](temperature-tests.xlsx)

These values-only exports contain the 60 readings recorded in the supplied `Data Collection Table.xlsx`. The spreadsheet has one sheet per run; the CSV puts them together with explicit measurement contexts. Times of day are preserved, while `elapsed_seconds` follows the documented ten-second reading intervals. No calendar date is inferred.

| Run | RTD measured | Reference measured | Readings |
| --- | --- | --- | --- |
| sample_indoor_w13f | Indoor air in the W13F sample test | Indoor air | 12 |
| run1_indoor_sbel | SBEL indoor air | Indoor air | 12 |
| run2_normal_wall | Normal external wall surface | Outdoor air | 12 |
| run3_cool_paint_wall | Cool-painted external wall surface | Outdoor air | 12 |
| zero_point_check | Ice-water bath | Ice-water bath, reference thermometer | 12 |

`reference_c` is the DeltaOHM reading for the four temperature runs and the reference thermometer for the zero-point check. `rtd_minus_reference_c` is calculated from the two saved readings; it is not automatically an accuracy error. The wall trials compare a surface with surrounding air.

The source notes describe a settling period before the trials and two-minute runs. A description in the original sample-run block also mentions SBEL despite its W13F heading; this export follows the W13F heading and the experiment narrative. The original numeric observations are unchanged.

The CSV and workbook were generated from the same rows. They contain no macros, external cloud connections or original Office metadata. Short trials and one-point checks do not establish long-term accuracy, end-to-end delivery latency or building energy savings.
