import styles from './OptionGroup.module.css'

type OptionGroupProps<Value extends string | number> = {
  label: string
  value: Value
  options: readonly { id: Value; name: string; hint?: string }[]
  onChange: (value: Value) => void
}

/** A row of buttons where one is selected. */
export function OptionGroup<Value extends string | number>(props: OptionGroupProps<Value>) {
  const { label, value, options, onChange } = props
  return (
    <div className={styles.group} role="group" aria-label={label}>
      {options.map(({ id, name, hint }) => (
        <button
          key={id}
          type="button"
          className={styles.option}
          title={hint}
          aria-pressed={id === value}
          onClick={() => onChange(id)}
        >
          {name}
        </button>
      ))}
    </div>
  )
}
