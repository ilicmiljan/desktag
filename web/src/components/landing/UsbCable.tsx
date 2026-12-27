import styles from './UsbCable.module.css'

/** A USB-C cable that plugs into the lower right edge of a round board. */
export function UsbCable({ isPluggedIn }: { isPluggedIn: boolean }) {
  return (
    <svg className={isPluggedIn ? styles.pluggedIn : styles.unplugged} width="1" height="1" aria-hidden="true">
      <g className={styles.plug}>
        <path className={styles.cord} d="M27 27C39 39 43 51 43 77V2000" />
        <path className={styles.cordLight} d="M27 25C40 38 44.5 51 44.5 77V2000" />
        <g transform="rotate(45)">
          <rect className={styles.connector} x="-11" y="-7" width="15" height="14" rx="4" />
          <rect className={styles.housing} x="0" y="-11" width="34" height="22" rx="6" />
          <rect className={styles.housing} x="32" y="-6" width="10" height="12" rx="3" />
          <rect className={styles.housingLight} x="4" y="-9" width="26" height="2" rx="1" />
        </g>
      </g>
    </svg>
  )
}
