# LinkForge Testing

## Testing Objective

To verify that processes exchange data correctly,
follow synchronization requirements and handle invalid input.

## Test Cases

| ID | Input | Expected Result |
|----|-------|-----------------|
| TC01 | hello world | HELLO WORLD |
| TC02 | hello   BNU | HELLO BNU |
| TC03 | abc123 | ABC123 |
| TC04 | Empty input | Input rejected |
| TC05 | Spaces only | Input rejected |
| TC06 | 500 characters | Accepted |
| TC07 | 501 characters | Input rejected |
| TC08 | hello! | HELLO! |

## IPC Verification

- Each child process has a different process ID.
- Process 1 preserves the original input.
- Process 2 writes normalized text into shared memory.
- Process 3 reads the data after the ready signal.
- Process 2 receives acknowledgement from Process 3.
- The parent waits for all children before cleanup.

## Automated Testing

Run the following command after compilation.

```bash
python3 test.py
```

The automated test suite covers 12 input cases and
20 additional runs using four parallel test workers.

## Expected Test Output

```text
PASS: 12 input cases
PASS: 20 runs across four parallel test workers
```

## Manual Testing

1. Launch the application.
2. Enter a sentence.
3. Run the workflow.
4. Verify process IDs and execution events.
5. Compare the processed text with the expected output.
6. Repeat with different inputs.
